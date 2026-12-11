#include "model.h"
#include <stdexcept>

ModelState Model::evolve(const ModelState& current, double ZS, double ZV,
                         double dt, double t) const {
    throw std::logic_error("Model::evolve: not defined for a generic Model");
}

double Model::getInitialVariance() const {
    throw std::logic_error("Model::getInitialVariance: not defined for a generic Model");
}

double Model::getInitialSpot() const {
    throw std::logic_error("Model::getInitialSpot: not defined for a generic Model");
}

Matrix Model::getCorrelationMatrix() const {
    throw std::logic_error("Model::getCorrelationMatrix: not defined for a generic Model");
}

ModelState Model::getInitialState() const {
    ModelState start;
    start.spot = getInitialSpot();
    start.variance = getInitialVariance();
    return start;
}

Model::Model(std::string modelName, double riskFreeRate, double dividendYield)
    : modelName(modelName), riskFreeRate(riskFreeRate), dividendYield(dividendYield) {}

std::string Model::getModelName() const {
    return modelName;
}

double Model::getRiskFreeRate() const {
    return riskFreeRate;
}

double Model::getDividendYield() const {
    return dividendYield;
}

void Model::setRiskFreeRate(double newRiskFreeRate) {
    riskFreeRate = newRiskFreeRate;
}

void Model::setDividendYield(double newDividendYield) {
    dividendYield = newDividendYield;
}

void Model::setModelName(std::string newName) {
    modelName = newName;
}

void Model::display() const {
    std::cout << "Model : " << modelName << " (r=" << riskFreeRate << ",q=" << dividendYield  << ")" << std::endl;
}