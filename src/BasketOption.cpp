#include "BasketOption.hpp"

#include "pnl/pnl_vector.h"
#include "pnl/pnl_matrix.h"
#include <iostream>

Basket::Basket(double T, int nbTimeSteps, int size, double strike, PnlVect *lambdas)
:Option(T, nbTimeSteps, size, strike, lambdas)
{
}

Basket::~Basket()
{
}

double Basket::payoff(const PnlVect *spot)
{
    double result = pnl_vect_scalar_prod(lambdas_, spot) - strike_; 
    return (result > 0.) ? result : 0;
}


