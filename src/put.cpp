#include "put.h"
#include <algorithm>

Put::Put(double strike, double maturity) : EuropeanOption(strike, maturity) {}

double Put::payoff(double spot) const {
    return std::max(getStrike() - spot, 0.0);
}

void Put::display() const {
    std::cout << "Put ";
    EuropeanOption::display();
}