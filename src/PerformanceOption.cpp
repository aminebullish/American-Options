#include "PerformanceOption.hpp"
#include <iostream>
#include "pnl/pnl_vector.h"
#include "pnl/pnl_matrix.h"


Performance::Performance(double T, int nbTimeSteps, int size, double strike, PnlVect *lambdas)
:Option(T, nbTimeSteps, size, strike, lambdas)
{
}

Performance::~Performance()
{
}

double Performance::payoff(const PnlVect *path)
{
    double result = pnl_vect_max(path) - strike_;
    return (result > 0.) ? result : 0;
}

