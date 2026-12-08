#include "european_option.h"

EuropeanOption::EuropeanOption(double strike, double maturity) : Option(strike, maturity) {}

void EuropeanOption::display() const {
    std::cout << "European ";
    Option::display(); 
}