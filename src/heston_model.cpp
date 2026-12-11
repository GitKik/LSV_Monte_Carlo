#include "heston_model.h"
#include <cmath>
#include <algorithm> 

HestonModel::HestonModel(double riskFreeRate, double dividendYield, 
                         double kappa, double theta, double xi, double rho,
                         double initialVariance, double initialSpot)
    : Model("Heston", riskFreeRate, dividendYield),
       kappa(kappa), theta(theta), xi(xi), rho(rho),
      initialVariance(initialVariance), initialSpot(initialSpot) {}

ModelState HestonModel::evolve(const ModelState& current, double ZS, double ZV,
                               double dt, double t) const {
    ModelState nextState;
    nextState.spot = evolveSpot(current.spot, current.variance, ZS, dt);
    nextState.variance = evolveVariance(current.variance, ZV, dt);
    return nextState;
}

double HestonModel::getInitialVariance() const {
    return initialVariance;
}

Matrix HestonModel::getCorrelationMatrix() const {
    Matrix correlation(2, 2);
    correlation.set(0, 0, 1.0);
    correlation.set(1, 0, rho);
    correlation.set(1, 1, std::sqrt(1.0 - rho * rho));
    return correlation;
}
double HestonModel::evolveVariance(double variance, double ZV, double dt) const {
    double vPlus = std::max(variance, 0.0); 
    double next = variance + kappa * (theta - vPlus) * dt + xi * std::sqrt(vPlus) * std::sqrt(dt) * ZV; 
    return std::max(next, 0.0); 
}

double HestonModel::evolveSpot(double spot, double variance, double ZS, double dt) const {
    double vPlus = std::max(variance, 0.0);
    double drift = (getRiskFreeRate() - getDividendYield() - 0.5 * vPlus) * dt; 
    double shock = std::sqrt(vPlus) * std::sqrt(dt) * ZS;
    return spot * std::exp(drift + shock); 
}

double HestonModel::getInitialSpot() const {
    return initialSpot;
}

double HestonModel::getKappa() const {
    return kappa;
}

double HestonModel::getTheta() const {
    return theta;
}

double HestonModel::getXi() const {
    return xi;
}

double HestonModel::getRho() const {
    return rho;
}

void HestonModel::setRho(double newRho) {
    rho = newRho;
}

void HestonModel::setKappa(double newKappa) {
    kappa = newKappa;
}

void HestonModel::setTheta(double newTheta) {
    theta = newTheta;
}

void HestonModel::setXi(double newXi) {
    xi = newXi;
}

void HestonModel::display() const {
    Model::display();
    std::cout << "(S0:= " << initialSpot << ",";
    std::cout << "V0:= " << initialVariance << ",";
    std::cout << "kappa:= " << kappa << ",";
    std::cout << "theta:= " << theta << ",";
    std::cout << "xi:= " << xi << ",";
    std::cout << "rho:= " << rho << ")" << std::endl;
}