#pragma once
#include <iostream>

// =============================================================
// Option (base class)
// 
// Holds what every option has: a strike K and a maturity T
// (Same structure as exercises)
// =============================================================
class Option {
public:
    // Initialising constructor.
    Option(double strike, double maturity);

    // Destructor
    virtual ~Option() {}

    // Redefined by Call and Put.
    virtual double payoff(double spot) const;

    // Setters 
    void setStrike(double newStrike);
    void setMaturity(double newMaturity);

    // Getters 
    double getStrike() const;
    double getMaturity() const;

    // Prints the strike and the maturity.
    void display() const;

private:
    double strike; //K
    double maturity; // T in years
};