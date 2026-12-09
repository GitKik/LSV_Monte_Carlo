#pragma once
#include <iostream>
#include <string>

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

    // Getters
    std::string getModelName() const;
    double getRiskFreeRate() const;
    double getDividendYield() const;

    // Setters
    void setRiskFreeRate(double newRiskFreeRate);
    void setDividendYield(double newDividendYield);

    // Prints the name, r and q.
    void display() const;

private:
    std::string modelName;
    double riskFreeRate;
    double dividendYield;
};