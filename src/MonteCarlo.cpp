#include "MonteCarlo.hpp"
#include "BlackScholesModel.hpp"

#include "pnl/pnl_random.h"
#include "pnl/pnl_matrix.h"
#include "pnl/pnl_vector.h"
#include <iostream>


using namespace std;


MonteCarlo::MonteCarlo(BlackScholesModel *mod, Option *opt, PnlRng *rng, int nbSamples, int regression)
    : mod_(mod)
    , opt_(opt)
    , rng_(rng)
    , nbSamples_(nbSamples)
    , regression_degree(regression)
{
    timestep = opt_->T_/ (double) opt_->nbTimeSteps_;
    
    tmp = pnl_vect_create_from_scalar(opt_->size_, 0);
    prices_at_tau = pnl_mat_create_from_scalar(nbSamples_, opt_->size_, 0);
    tau = pnl_vect_create_from_scalar(nbSamples_, opt_->T_);
    CanonicalBase = pnl_basis_create_from_degree(PNL_BASIS_CANONICAL, regression_degree, opt_->size_);
    y = pnl_vect_create_from_scalar(nbSamples_, 0);
    x = pnl_mat_create_from_scalar(nbSamples_, opt_->size_, 0);
    alpha = pnl_vect_create_from_scalar(CanonicalBase->nb_func, 0);

    prices_at_t = pnl_mat_create_from_scalar(nbSamples_, opt_->size_, 0);
    tmpPath = pnl_mat_create_from_scalar(2, opt_-> size_, 0);
    tmpVect = pnl_vect_create_from_scalar(opt_-> size_, 0);
}

MonteCarlo::~MonteCarlo()
{
    pnl_vect_free(&tmp);
    pnl_vect_free(&tau);
    pnl_vect_free(&y);
    pnl_mat_free(&prices_at_tau);
    pnl_mat_free(&x);
    pnl_basis_free(&CanonicalBase);
    pnl_mat_free(&prices_at_t);
    pnl_mat_free(&tmpPath);
    pnl_vect_free(&tmpVect);

}

void MonteCarlo::Longstaff_Schwartz_standard(double &prix) {
    double continuation_value_at_0 = 0;
    double tn = opt_->T_;

    mod_-> assetAll(prices_at_tau, opt_->T_, opt_->nbTimeSteps_, nbSamples_, rng_);

    for (int n = opt_->nbTimeSteps_-1; n > 0; n--){
      tn = timestep*n;
      for (int m = 0; m < nbSamples_; m++) {
            pnl_mat_get_row(tmp, prices_at_tau, m);
            LET(y,m) = exp(- mod_->r_ * GET(tau,m)) * opt_->payoff(tmp);
            pnl_mat_get_row(tmp, (PnlMat *)pnl_array_get(mod_->paths, m), n);
            pnl_mat_set_row(x, tmp, m);
      }
      pnl_basis_fit_ls(CanonicalBase, alpha, x, y);
      for (int m = 0; m < nbSamples_; m++){
        pnl_mat_get_row(tmp, (PnlMat *)pnl_array_get(mod_->paths, m), n);
        if (exerciseNow(tmp, tn)){
          LET(tau, m) = tn;
          pnl_mat_set_row(prices_at_tau, tmp, m);
        }
        if (n == 1){
          pnl_mat_get_row(tmp, prices_at_tau, m);
          continuation_value_at_0 += exp(-mod_->r_ * GET(tau,m))*opt_->payoff(tmp);
        }
      }
    }
    continuation_value_at_0 /= nbSamples_;
    prix = max(continuation_value_at_0, opt_->payoff(mod_->spot_));
}

void MonteCarlo::Longstaff_Schwartz_Simulation_Retrograde(double &prix) {
    double continuation_value_at_0 = 0.;
    double tn = opt_->T_;
    for (int m = 0;  m < nbSamples_; m++){
      mod_->asset(tmpPath, opt_->T_, 1, rng_);
      pnl_mat_get_row(tmpVect, tmpPath, 1);
      pnl_mat_set_row(prices_at_t, tmpVect, m);
      pnl_mat_set_row(prices_at_tau, tmpVect, m);
    }
    for (int n = opt_->nbTimeSteps_-1; n > 0; n--){
      tn = timestep*n;
      for (int m = 0; m < nbSamples_; m++) {
            pnl_mat_get_row(tmp, prices_at_tau, m);
            LET(y,m) = exp(- mod_->r_ * GET(tau,m)) * opt_->payoff(tmp);
            pnl_mat_get_row(tmp, prices_at_t, m);
            mod_->simulateConditionnal(tmp, timestep, tn, opt_->T_, rng_);
            pnl_mat_set_row(prices_at_t , tmp, m);
            pnl_mat_set_row(x, tmp, m);
      }
      pnl_basis_fit_ls(CanonicalBase, alpha, x, y);
      for (int m = 0; m < nbSamples_; m++){
        pnl_mat_get_row(tmp, prices_at_t, m);
        if (exerciseNow(tmp, tn)){
          LET(tau, m) = tn;
          pnl_mat_set_row(prices_at_tau, tmp, m);
        }
        if (n == 1){
          pnl_mat_get_row(tmp, prices_at_tau, m);
          continuation_value_at_0 += exp(-mod_->r_ * GET(tau,m))*opt_->payoff(tmp);
        }
      }
    }
    continuation_value_at_0 /= nbSamples_;
    prix = max(continuation_value_at_0, opt_->payoff(mod_->spot_));
}


bool MonteCarlo::exerciseNow(PnlVect *prices_at_t, double tn){
  
  double exerciseNow = exp(mod_->r_ * timestep)*exp(-mod_->r_ * tn) * opt_->payoff(prices_at_t);

  double exerciseLater = pnl_basis_eval_vect(CanonicalBase, alpha, prices_at_t);

  return (exerciseLater < exerciseNow && exerciseNow > 0);
}
