#pragma once
#include "model.h"
#include "heston_model.h"
#include "local_volatility.h"

// =============================================================
// LSVModel : Model
// 
// It is a Model and has a HestonModel and a LocalVolatility 
// =============================================================
class LSVModel : public Model {
public:
    LSVModel(const HestonModel& heston, const LocalVolatility& localVol);

    // Leverage function 
    double getLeverage(double t, double spot) const;

    // Evolve the spot 
    double evolveSpot(double spot, double variance, double ZS, double dt, double t) const;

    // Getters
    double getInitialSpot() const;
    const HestonModel& getHeston() const; 
    const LocalVolatility& getLocalVol() const;
    bool getUseEstimatedLeverage() const;

    // Setters
    void setUseEstimatedLeverage(bool use);

    void display() const;

private:
    HestonModel heston; // Sto Vol
    LocalVolatility localVol; // Local Vol
    bool useEstimatedLeverage; // true if we use the local volatility, false if we use the Heston model (L(t, S) = 1)
};