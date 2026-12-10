#pragma once
// Default Constants

const double DEFAULT_MIN_VOL = 0.05;
const double DEFAULT_REF_VOL = 0.20; 
const double DEFAULT_SLOPE = 0.0005;
const double DEFAULT_STRIKE = 100.0;

// =============================================================
// LocalVolatility
// 
// Local volatility function given in the subject:
//   sigma_loc(S) = max(minVol, refVol + slope (strike - S))
// =============================================================
class LocalVolatility {
public:
    LocalVolatility();

    // Other parameters for testing 
    LocalVolatility(double minVol, double refVol, double slope, double strike);

    double getLocalVolatility(double spot) const;

    void display() const;

private:
    double minVol; // floor (:= 0.05)
    double refVol; // reference vol (:= 0.20)
    double slope; // step between the reference and the floor (:= 0.0005)
    double strike; // Ref Strike for the spot (:= 100)
};