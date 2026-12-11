#pragma once
#include <iostream>
#include <string>
#include "matrix.h"

// =============================================================
// ModelState
// 
// The two values a model moves at each t.
// =============================================================
struct ModelState {
    double spot; // S
    double variance;  // V
};

// =============================================================
// Model 
// 
// Using the base of the exercise : a name, the risk-free
// rate r and the dividend yield q. HestonModel and LSVModel 
// inherit from it.
// =============================================================
class Model {
public:
    Model(std::string modelName, double riskFreeRate, double dividendYield);
    virtual ~Model() {}
    
    virtual ModelState evolve(const ModelState& current, double ZS, double ZV, double dt, double t) const;

    virtual double getInitialSpot() const;
    virtual double getInitialVariance() const;
    virtual Matrix getCorrelationMatrix() const;
    // Getters
    ModelState getInitialState() const;
    std::string getModelName() const;
    double getRiskFreeRate() const;
    double getDividendYield() const;

    // Setters
    void setRiskFreeRate(double newRiskFreeRate);
    void setDividendYield(double newDividendYield);

    // Prints the name, r and q
    void display() const;
protected:
    void setModelName(std::string newName);

private:
    std::string modelName;
    double riskFreeRate;
    double dividendYield;
};