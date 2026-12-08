#pragma once
#include "european_option.h"

// =============================================================
// Call : EuropeanOption
// 
// European call: max(S_T - K, 0) at T
// =============================================================
class Call : public EuropeanOption {
public:
    Call(double strike, double maturity);

    // Payoff at maturity for a given spot S_T.
    double payoff(double spot) const;

    // Redefines display: prints "Call" then the option details.
    void display() const;
};