#pragma once

#include "Option.hpp"
#include "BlackScholesModel.hpp"
#include "pnl/pnl_random.h"
#include "pnl/pnl_basis.h"


class MonteCarlo
{
public:
    BlackScholesModel *mod_; /*! pointeur vers le modèle */
    Option *opt_; /*! pointeur sur l'option */
    PnlRng *rng_; /*! pointeur sur le générateur */
    int nbSamples_; /*! nombre de tirages Monte Carlo */
    double timestep;
    PnlVect *alpha;
    int regression_degree;
    PnlVect* tmp;
    PnlMat* prices_at_tau;
    PnlVect* tau;
    PnlBasis* CanonicalBase;
    PnlVect* y;
    PnlMat* x;

    PnlMat* prices_at_t;
    PnlMat* tmpPath;
    PnlVect* tmpVect;
    /**
     * Constructeur
     */
    MonteCarlo(BlackScholesModel *mod, Option *opt, PnlRng *rng, int nbSamples, int regression);
    /**
     * Destructeur
     */
    ~MonteCarlo();
    bool exerciseNow(PnlVect *currentPricesAtTn, double tn);

    void Longstaff_Schwartz_standard(double &prix);
    void Longstaff_Schwartz_Simulation_Retrograde(double &prix);
};


