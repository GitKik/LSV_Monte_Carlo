#pragma once
#include "option.h"

// =============================================================
// EuropeanOption : Option
// 
// (Same as Option as we don't create american options in the project)
// =============================================================
class EuropeanOption : public Option {
public:
    EuropeanOption(double strike, double maturity);

    // Redefines Option::display to say the exercise style.
    void display() const;
};