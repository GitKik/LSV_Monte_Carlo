#include "call.h"
#include <algorithm>

Call::Call(double strike, double maturity) : EuropeanOption(strike, maturity) {}

double Call::payoff(double spot) const {
    return std::max(spot - getStrike(), 0.0);
}

void Call::display() const {
    std::cout << "Call ";
    EuropeanOption::display();
}