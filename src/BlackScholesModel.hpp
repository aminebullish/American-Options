#pragma once

#include "pnl/pnl_random.h"
#include "pnl/pnl_vector.h"
#include "pnl/pnl_matrix.h"
#include "pnl/pnl_array.h"

/// \brief Modèle de Black Scholes
class BlackScholesModel
{
public:
    int size_; /// nombre d'actifs du modèle
    double r_; /// taux d'intérêt
    double rho_; /// paramètre de corrélation
    PnlVect *sigma_; /// vecteur de volatilités
    PnlVect *spot_; /// valeurs initiales des sous-jacents
    PnlMat *corr; /// Transformée de Cholesky de la matrice corrélation
    PnlVect *trend_; /// le paramétre de tendance
    PnlVect *G;
	PnlVect *Ld;
    double div_;
    PnlVect* tmp_tn;
    PnlArray* paths;
    PnlMat* tmpPath;

    double spot; 
    double sigma;
    double std;
    double prod_scal;

    /**
     *Constructeurs
     */
    BlackScholesModel(int size, double r, double rho, PnlVect *sigma, PnlVect *spot, double div);
    ~BlackScholesModel();
    /**
     * Génère une trajectoire du modèle et la stocke dans path
     *
     * @param[out] path contient une trajectoire du modèle.
     * C'est une matrice de taille (nbTimeSteps+1) x d
     * @param[in] T  maturité
     * @param[in] nbTimeSteps nombre de dates de constatation
     */
    void asset(PnlMat *path, double T, int nbTimeSteps, PnlRng *rng);
    void assetAll(PnlMat *currentPricesAtTaun, double T, int nbTimeSteps, int nbpath, PnlRng *rng);

    void simulateConditionnal(PnlVect *currentPricesAtTn, double step, double tn, double mat, PnlRng* rng);

    





};


