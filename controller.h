// Smart Irrigation Controller - Iteration 4
// File: controller.h
// Owner: Nyesha Sinha
// Purpose: Defines the irrigation controller class.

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

    int timerDays;
    int smartDays;

public:
    IrrigationController();

    bool runTimerController();
    bool runSmartController(GardenSimulation& simulation);
    bool changeSettings();

    double getTimerWaterUsed() const;
    double getSmartWaterUsed() const;

    int getTimerDays() const;
    int getSmartDays() const;
};

#endif