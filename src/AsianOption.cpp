#include "AsianOption.hpp"
#include <math.h>       /* pow */
#include "pnl/pnl_vector.h"
#include "pnl/pnl_matrix.h"
#include <iostream>


Asian::Asian(double T, int nbTimeSteps, int size, double strike, PnlVect *lambdas)
:Option(T, nbTimeSteps, size, strike, lambdas)
{
}

Asian::~Asian()
{
}

double Asian::payoff(const PnlVect *path)
{
    double result = strike_ - pow(pnl_vect_prod(path), 1./(size_));
    return (result > 0.) ? result : 0;
}


