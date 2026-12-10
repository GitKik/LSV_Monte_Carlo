#include "local_volatility.h"
#include <iostream>
#include <algorithm>   

LocalVolatility::LocalVolatility()
    : minVol(DEFAULT_MIN_VOL), refVol(DEFAULT_REF_VOL), slope(DEFAULT_SLOPE), strike(DEFAULT_STRIKE) {}

LocalVolatility::LocalVolatility(double minVol, double refVol,
                                 double slope, double strike)
    : minVol(minVol), refVol(refVol), slope(slope), strike(strike) {}

double LocalVolatility::getLocalVolatility(double spot) const {
    return std::max(minVol, refVol + slope * (strike - spot));
}

void LocalVolatility::display() const {
    std::cout << "sigma_loc(S) = max(" << minVol << ", " << refVol
              << " + " << slope << " * (" << strike << " - S))" << std::endl;
}