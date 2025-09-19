#pragma once

#include "Option.hpp"

#include "pnl/pnl_vector.h"
#include "pnl/pnl_matrix.h"

class Asian : public Option
{
public:
    Asian(double T, int nbTimeSteps, int size, double strike, PnlVect *lambdas);
    ~Asian();
    double payoff(const PnlVect *path);
};
