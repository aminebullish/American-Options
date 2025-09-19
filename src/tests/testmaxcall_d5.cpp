#include "../PerformanceOption.hpp"
#include "../BlackScholesModel.hpp"
#include "../MonteCarlo.hpp"

#include <iostream>

int main(){
    double prix = 0;
    double T_ = 3;
    int size_ = 5;
    double strike = 100;
    int nbTimeSteps = 9;
    double spot_ = 100;
    double vol = 0.2;
    double r = 0.05;
    double rho = 0.;
    double div = 0.1;
    double coef = 1.;
    long M = 100000;
    int reg = 3;

    PnlRng *rng = pnl_rng_create(PNL_RNG_MERSENNE);
    pnl_rng_sseed(rng, time(NULL));
    PnlVect *sigma = pnl_vect_create_from_scalar(size_,vol);
    PnlVect *spot = pnl_vect_create_from_scalar(size_, spot_);  
    PnlVect *lambdas = pnl_vect_create_from_scalar(size_, coef);

    BlackScholesModel *pbs = new BlackScholesModel(size_, r, rho, sigma, spot, div);
    Performance *bas = new Performance(T_, nbTimeSteps, size_, strike, lambdas);
    MonteCarlo *ms = new MonteCarlo(pbs, bas, rng, M, reg);
    
    ms->Longstaff_Schwartz(prix);
    std::cout << "Prix = " << prix << std::endl;

    pnl_vect_free(&lambdas);
    pnl_vect_free(&spot);
    pnl_vect_free(&sigma);
    return 0;
}