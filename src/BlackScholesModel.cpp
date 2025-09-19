#include "BlackScholesModel.hpp"

#include "pnl/pnl_matrix.h"
#include "pnl/pnl_vector.h"
#include <iostream>
#include "pnl/pnl_array.h"


BlackScholesModel::BlackScholesModel(int size, double r, double rho, PnlVect *sigma, PnlVect *spot, double div)
{
    size_ = size;
    r_ = r;
    rho_ = rho;
    sigma_ = sigma;
    spot_ = spot;
    div_ = div;
    corr = pnl_mat_create_from_scalar(size_, size_, rho_);
    for(int k = 0; k < size_; k++)
	{
      pnl_mat_set(corr, k, k, 1);
    }
    pnl_mat_chol(corr);
    G = pnl_vect_create(size_);
	Ld = pnl_vect_create(size_);
    tmp_tn = pnl_vect_create_from_scalar(size_, 0);
    tmpPath = pnl_mat_create_from_scalar(2, size, 0);


}

BlackScholesModel::~BlackScholesModel()
{
    pnl_mat_free(&corr);
    pnl_mat_free(&tmpPath);
    pnl_vect_free(&G);
	pnl_vect_free(&Ld);
    pnl_vect_free(&tmp_tn);
    pnl_mat_free(&tmpPath);
    //pnl_array_free(&paths);
}

void BlackScholesModel::asset(PnlMat *path, double T, int nbTimeSteps, PnlRng *rng)
{
	double sigma_d, x, prod_scal;
    double step = T / (double) nbTimeSteps;
    double sq_step = sqrt(step);

    pnl_mat_set_row(path, spot_, 0);

	for (int i = 1; i < nbTimeSteps + 1; i++)
	{
		pnl_vect_rng_normal(G, size_, rng);
		for (int d = 0; d < size_; d++)
		{
			pnl_mat_get_row(Ld, corr, d);
            prod_scal = pnl_vect_scalar_prod(Ld, G);
			sigma_d = GET(sigma_, d);
			MLET(path, i, d) = MGET(path, i-1, d) * exp((r_ - div_ - sigma_d * sigma_d / 2.) * step 
                                                        + sigma_d * sq_step * prod_scal);
		}
	}
}

void BlackScholesModel::assetAll(PnlMat *currentPricesAtTaun, double T, int nbTimeSteps, int M, PnlRng *rng)
{
    paths = pnl_array_create(M);

    for (int k = 0; k < M; k++){

        PnlMat* path = pnl_mat_create_from_scalar(nbTimeSteps + 1, size_, 0); 

        asset(path, T, nbTimeSteps, rng);

        pnl_mat_get_row(tmp_tn, path, nbTimeSteps);
        pnl_mat_set_row(currentPricesAtTaun, tmp_tn, k);
        
        pnl_array_set(paths, k, (PnlObject*)path);
    }
}


void BlackScholesModel::simulateConditionnal(PnlVect *currentPricesAtTn, double step, double tn, double mat, PnlRng* rng){
    
    pnl_vect_rng_normal(G, size_, rng);

    for (int i = 0 ; i < currentPricesAtTn->size ; i++ ) {
        spot = GET(spot_, i);
        sigma = GET(sigma_,i);

        pnl_mat_get_row(Ld, corr, i);
        prod_scal = pnl_vect_scalar_prod(Ld, G);

        std = sigma * sqrt( tn * step / (tn + step)) * prod_scal;
        
        LET(currentPricesAtTn, i) = spot*exp((tn / (tn+step))*log(GET(currentPricesAtTn,i)/(spot)) + std);
    }
}