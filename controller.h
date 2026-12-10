// Smart Irrigation Controller - Final Project
// File: controller.h
// Owner: Nyesha Sinha
// Purpose: Defines the irrigation controller class,
// configurable settings, and simulation result interfaces.

#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "simulation.h"

class IrrigationController {
private:
    // Configurable controller settings
    double moistureThreshold; // Soil moisture threshold (%)
    int wateringInterval;     // Timer watering interval (days)
    double waterPerSession;   // Water per watering session (liters)

    // Stored water usage results
    double timerWaterUsed;    // Total timer water usage (liters)
    double smartWaterUsed;    // Total smart water usage (liters)

    // Completed simulation durations
    int timerDays;            // Timer simulation duration (days)
    int smartDays;            // Smart simulation duration (days)

public:
    // Initializes default settings and clears simulation results.
    IrrigationController();

    // Runs the fixed-interval timer controller.
    // Returns true on successful completion.
    bool runTimerController();

    // Runs the moisture-based smart controller using rainfall data.
    // Parameter: simulation - garden simulation containing rainfall data.
    // Returns true on successful completion.
    bool runSmartController(GardenSimulation& simulation);

    // Allows the user to modify controller settings.
    // Returns true if a setting is successfully updated.
    bool changeSettings();

    // Returns total timer controller water usage in liters.
    double getTimerWaterUsed() const;

    // Returns total smart controller water usage in liters.
    double getSmartWaterUsed() const;

    // Returns the timer simulation duration in days.
    int getTimerDays() const;

    // Returns the smart simulation duration in days.
    int getSmartDays() const;
};

#endif // CONTROLLER_H