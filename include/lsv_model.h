#pragma once
#include "model.h"
#include "heston_model.h"
#include "local_volatility.h"

// =============================================================
// LSVModel : Model
// 
// It is a Model and has a HestonModel and a LocalVolatility 
// =============================================================
class LSVModel : public HestonModel {
public:
    LSVModel(const HestonModel& heston, const LocalVolatility& localVol);

    // Overrides of the base class Model
    ModelState evolve(const ModelState& current, double ZS, double ZV,
                      double dt, double t) const override; 

    // Leverage function 
    double getLeverage(double t, double spot) const;

    // Evolve the spot 
    double evolveSpot(double spot, double variance, double ZS, double dt, double t) const;

    // Getters
    const HestonModel& getHeston() const; 
    const LocalVolatility& getLocalVol() const;
    bool getUseEstimatedLeverage() const;

    // Setters
    void setUseEstimatedLeverage(bool use);

    void display() const;

private:
    LocalVolatility localVol; // Local Vol
    bool useEstimatedLeverage; // true if we use the local volatility, false if we use the Heston model (L(t, S) = 1)
};