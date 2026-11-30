// Smart Irrigation Controller - Iteration 4
// File: results.h
// Owner: Claire Kwon
// Purpose: Defines the class that compares water usage and saves results to CSV.

#ifndef RESULTS_H
#define RESULTS_H

#include "simulation.h"

class ResultsManager {
private:
    double timerWaterUsed;
    double smartWaterUsed;
    int timerDays;
    int smartDays;
    bool timerDone;
    bool smartDone;
    int smartRunNumber;              // which rainfall run the smart result used
    GardenSimulation* simulation;    // points to the garden data for the CSV

    bool resultsAreReady() const;

public:
    ResultsManager();

    void compareWaterUsage();
    void saveResultsToCSV();

    // The menu calls these after a controller runs or the settings change
    void setTimerResult(double liters, int days);
    void setSmartResult(double liters, int days);
    void clearAllResults();
    void setSimulation(GardenSimulation* sim);
};

#endif
