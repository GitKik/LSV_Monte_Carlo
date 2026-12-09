#include "model.h"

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

void Model::display() const {
    std::cout << "Model : " << modelName << " (r=" << riskFreeRate << ",q=" << dividendYield  << ")" << std::endl;
}