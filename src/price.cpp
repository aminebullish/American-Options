#include <iostream>
#include <string>
#include "3rdparty/jlparser/include/jlparser/parser.hpp"
#include "pnl/pnl_random.h"
#include "pnl/pnl_matrix.h"
#include "pnl/pnl_vector.h"
#include "Option.hpp"
#include "AsianOption.hpp"
#include "BasketOption.hpp"
#include "PerformanceOption.hpp"
#include "BlackScholesModel.hpp"
#include "MonteCarlo.hpp"
#include "PricingResults.hpp"
#include <chrono>
using namespace std::chrono;
using namespace std;

int main(int argc, char **argv)
{
    double T, r, strike, rho, div;
    PnlVect *spot, *sigma, *divid, *lambdas;
    string type;
    int size;
    int n_samples, N, reg;

    char *infile = argv[1];
    Param *P = new Parser(infile);

    P->extract("option type", type);
    P->extract("maturity", T);
    P->extract("model size", size);
    P->extract("spot", spot, size);
    P->extract("volatility", sigma, size);
    P->extract("interest rate", r);
    if (P->extract("dividend rate", divid, size, true) == false)
    {
        divid = pnl_vect_create_from_zero(size);
    }
    P->extract("strike", strike);
    P->extract("MC iterations", n_samples);
    P->extract("dates", N);
    P->extract("degree for polynomial regression", reg);
    P->extract("correlation", rho);
    if (P->extract("payoff coefficients", lambdas, size, true) == false)
    {
        lambdas = pnl_vect_create_from_scalar(size, 1);
    }
    
    div = pnl_vect_get(divid, 0);


    Option *opt;
    if (type == "geometric_put") {
        P->extract("strike", strike);
        opt = new Asian(T, N, size, strike, lambdas);
    } else if (type == "exchange") {
        P->extract("strike", strike);
        opt = new Basket(T, N, size, strike, lambdas);
    } else if (type == "bestof") {
        opt = new Performance(T, N, size, strike, lambdas);
    } else {
        std::cout << "Unknown option type" << std::endl;
        exit(1); 
    }

    BlackScholesModel *bs = new BlackScholesModel(size, r, rho, sigma, spot, div);
    PnlRng *rng = pnl_rng_create(PNL_RNG_MERSENNE);
    pnl_rng_sseed(rng, time(NULL));
    MonteCarlo mc(bs, opt, rng, n_samples, reg);

    double prix;
    auto start = high_resolution_clock::now();
    mc.Longstaff_Schwartz_Simulation_Retrograde(prix);
    auto stop = high_resolution_clock::now();

    PricingResults res(prix);
    std::cout << res << std::endl;
    // cout << "time : " << duration_cast<microseconds>(stop - start).count()*pow(10, -6)<< "s" << endl;

    pnl_vect_free(&spot);
    pnl_vect_free(&sigma);
    pnl_vect_free(&divid);
    pnl_vect_free(&lambdas);
    delete P;
    delete bs;
    delete opt;

    exit(0);
}
