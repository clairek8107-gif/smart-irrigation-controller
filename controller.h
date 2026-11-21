
#ifndef CONTROLLER_H
#define CONTROLLER_H
#include "simulation.h"

class IrrigationController {
private:
    double moistureThreshold;
    int wateringInterval;
    double waterPerSession;
    double timerWaterUsed;
    double smartWaterUsed;

public:
    IrrigationController();

    void runTimerController();
    void runSmartController(GardenSimulation& simulation);
    void changeSettings();
    double getTimerWaterUsed() const;
    double getSmartWaterUsed() const;
};

#endif
