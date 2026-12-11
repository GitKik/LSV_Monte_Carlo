#include "lsv_model.h"
#include <cmath>
#include <algorithm>

LSVModel::LSVModel(const HestonModel& heston, const LocalVolatility& localVol)
    : HestonModel(heston), localVol(localVol), useEstimatedLeverage(false) {
    setModelName("LSV");
}

ModelState LSVModel::evolve(const ModelState& current, double ZS, double ZV,
                            double dt, double t) const {
    double L = getLeverage(t, current.spot);
    double vPlus = std::max(current.variance, 0.0);
    double drift = (getRiskFreeRate() - getDividendYield() - 0.5 * L * L * vPlus) * dt;
    double shock = L * std::sqrt(vPlus) * std::sqrt(dt) * ZS;

    ModelState next;
    next.spot = current.spot * std::exp(drift + shock);
    next.variance = evolveVariance(current.variance, ZV, dt);
    return next;
}
double LSVModel::getLeverage(double t, double spot) const {
    // We don't need t in our levrage function, but could be used in a more complex model.
    if (useEstimatedLeverage) {
        return localVol.getLocalVolatility(spot) / std::sqrt(getTheta());
    } else {
        return 1.0; // No leverage, Heston model
    }
}

double LSVModel::evolveSpot(double spot, double variance, double ZS, double dt, double t) const {
    double L = getLeverage(t, spot);
    double vPlus = std::max(variance, 0.0);
    double drift = (getRiskFreeRate() - getDividendYield() - 0.5 * L * L * vPlus) * dt;
    double shock = L * std::sqrt(vPlus) * std::sqrt(dt) * ZS;
    return spot * std::exp(drift + shock);
}


const LocalVolatility& LSVModel::getLocalVol() const {
    return localVol;
}

bool LSVModel::getUseEstimatedLeverage() const {
    return useEstimatedLeverage;
}

void LSVModel::setUseEstimatedLeverage(bool use) {
    useEstimatedLeverage = use;
}

void LSVModel::display() const {
    Model::display();
    std::cout << "L(t, S) = ";
    if (useEstimatedLeverage) {
        localVol.display();
    } else {
        std::cout << "1" << std::endl;
    }
}