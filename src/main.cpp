#include <iostream>
#include <cmath>
#include "matrix.h"
#include "call.h"
#include "put.h"
#include "heston_model.h"
#include "local_volatility.h"
#include "lsv_model.h"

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

void showModels() {
    double r = 0.03;
    double q = 0.0;
    double kappa = 2.0;
    double theta = 0.04;
    double xi = 0.20;
    double rho = -0.5;
    double V0 = 0.04;
    double S0 = 100.0; 

    HestonModel heston(r, q, kappa, theta, xi, rho, V0, S0);
    heston.display();
    std::cout << std::endl;

    LocalVolatility localVol;
    LSVModel lsv(heston, localVol);
    lsv.display();
    std::cout << std::endl;

    double dt = 1.0 / 252.0;
    std::cout << "  Heston: " << heston.evolveSpot(100.0, 0.04, 1.0, dt) << std::endl;
    std::cout << "  LSV:    " << lsv.evolveSpot(100.0, 0.04, 1.0, dt, 0.0) << std::endl;
}


int main() {
    showSetup();
    showModels();
    return 0;
}