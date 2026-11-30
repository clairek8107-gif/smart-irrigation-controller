// Smart Irrigation Controller - Iteration 4
// File: results.h
// Owner: Claire Kwon
// Purpose: Defines the class that compares water usage and saves results to CSV.

#ifndef RESULTS_H
#define RESULTS_H

#include <string>
#include "simulation.h"

class ResultsManager {
private:
    double timerWaterUsed;
    double smartWaterUsed;
    int timerDays;
    int smartDays;
    bool timerDone;
    bool smartDone;
    int smartRunNumber;              // rainfall run the smart result was made from
    GardenSimulation* simulation;    // points to the garden data for the CSV

    bool resultsAreReady(std::string& reason) const;
    double percentSaved() const;

public:
    ResultsManager();

    void compareWaterUsage();
    void saveResultsToCSV();

    // The menu calls these after each controller finishes
    void setTimerResult(double liters, int days);
    void setSmartResult(double liters, int days);
    void clearSmartResult();
    void clearAllResults();
    void setSimulation(GardenSimulation* sim);
};

#endif
