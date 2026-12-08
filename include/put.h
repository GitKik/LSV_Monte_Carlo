#pragma once
#include "european_option.h"

// =============================================================
// Put : EuropeanOption
// 
// European put: max(K - S_T, 0) at T
// =============================================================
class Put : public EuropeanOption {
public:
    Put(double strike, double maturity);

    // Payoff at maturity for a given spot S_T.
    double payoff(double spot) const;

    // Redefines display: prints "Call" then the option details.
    void display() const;
};