#include "option.h"

Option::Option(double strike, double maturity) : strike(strike), maturity(maturity) {}

void Option::setStrike(double newStrike) {
    strike = newStrike;
}

void Option::setMaturity(double newMaturity) {
    maturity = newMaturity;
}

double Option::getStrike() const {
    return strike;
}

double Option::getMaturity() const {
    return maturity;
}

void Option::display() const {
    std::cout << "Option (K=" << strike << ", T=" << maturity << ")" << std::endl;
}