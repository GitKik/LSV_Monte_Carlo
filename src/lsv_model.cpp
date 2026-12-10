#include "lsv_model.h"
#include <cmath>
#include <algorithm>

LSVModel::LSVModel(const HestonModel& heston, const LocalVolatility& localVol)
    : Model("LSV", heston.getRiskFreeRate(), heston.getDividendYield()),
      heston(heston), localVol(localVol), useEstimatedLeverage(false) {}

double LSVModel::getLeverage(double t, double spot) const {
    // We don't need t in our levrage function, but could be used in a more complex model.
    if (useEstimatedLeverage) {
        return localVol.getLocalVolatility(spot) / std::sqrt(heston.getTheta());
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

double LSVModel::getInitialSpot() const {
    return heston.getInitialSpot();
}

const HestonModel& LSVModel::getHeston() const {
    return heston;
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
    std::cout << "Initial Spot: " << getInitialSpot() << std::endl;
    heston.display();
    std::cout << "L(t, S) = ";
    if (useEstimatedLeverage) {
        localVol.display();
    } else {
        std::cout << "1" << std::endl;
    }
}