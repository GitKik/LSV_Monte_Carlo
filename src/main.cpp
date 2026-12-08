#include <iostream>
#include <cmath>
#include "matrix.h"
#include "call.h"
#include "put.h"

void showSetup() {
    // MC Parameters
    double strike = 100.0;
    double maturity = 1.0;
    double rho = -0.5;

    // Call and Put options
    Call call(strike, maturity);
    Put put(strike, maturity);
    call.display();
    std::cout << std::endl;
    put.display();
    std::cout << std::endl;

    // Correlation matrix
    Matrix corr(2, 2);
    corr.set(0, 0, 1.0);
    corr.set(0, 1, 0.0);
    corr.set(1, 0, rho);
    corr.set(1, 1, std::sqrt(1.0 - rho * rho));

    std::cout << "Correlation matrix C (rho = " << rho << "):" << std::endl;
    corr.display();
    std::cout << std::endl;
}

int main() {
    showSetup();
    return 0;
}