#pragma once
#include "model.h"

// =============================================================
// HestonModel : Model
// 
// Stochastic variance + Euler for steps 
// =============================================================
class HestonModel : public Model {
public:
    HestonModel(double riskFreeRate, double dividendYield, 
                double kappa, double theta, double xi, double rho,
                double initialVariance, double initialSpot);

    // Euler step of the variance (function required by the subject).
    double evolveVariance(double variance, double ZV, double dt) const;

    // Euler step for Spot (Was not in the subject, added because it made sense).
    double evolveSpot(double spot, double variance, double ZS, double dt) const;

    // Getters
    double getInitialSpot() const;
    double getInitialVariance() const;
    double getKappa() const;
    double getTheta() const;
    double getXi() const;
    double getRho() const;

    // Setters
    void setRho(double newRho);
    void setKappa(double newKappa);
    void setTheta(double newTheta);
    void setXi(double newXi);

    void display() const;

private:
    double kappa; // mean-reversion speed
    double theta; // long-run variance
    double xi; // volatility of variance
    double rho; // correlation spot / vol
    double initialVariance; // V0
    double initialSpot; // S0
};