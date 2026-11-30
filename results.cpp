// Smart Irrigation Controller - Iteration 4
// File: results.cpp
// Owner: Claire Kwon
// Purpose: Compares timer and smart water usage and saves all results to a CSV file.

#include <iostream>
#include <fstream>
#include "results.h"

using namespace std;

// Starts with no controller results - Claire
ResultsManager::ResultsManager() {
    timerWaterUsed = 0.0;
    smartWaterUsed = 0.0;
    timerDays = 0;
    smartDays = 0;
    timerDone = false;
    smartDone = false;
    smartRunNumber = 0;
    simulation = nullptr;
}

// Checks that both results exist, match in length and are up to date - Claire
// Prints what to do if they are not ready.
bool ResultsManager::resultsAreReady() const {
    if (!timerDone || !smartDone) {
        cout << "Run both the timer controller (3) and smart controller (4) first.\n";
        return false;
    }

    if (timerDays != smartDays) {
        cout << "Simulation durations must match.\n";
        cout << "Timer ran " << timerDays << " days, smart ran "
             << smartDays << " days.\n";
        cout << "Rerun the timer controller with " << smartDays << " days.\n";
        return false;
    }

    if (smartRunNumber != simulation->getRunNumber()) {
        cout << "The rainfall data changed after the smart controller ran.\n";
        cout << "Rerun the smart controller (4).\n";
        return false;
    }

    return true;
}

// T05: shows how much water the smart controller saved compared to the timer - Claire
void ResultsManager::compareWaterUsage() {
    cout << "\n===== WATER USAGE COMPARISON =====\n";

    if (!resultsAreReady()) {
        return;
    }

    cout << "Simulation length: " << timerDays << " days\n";
    cout << "Timer controller: " << timerWaterUsed << " liters\n";
    cout << "Smart controller: " << smartWaterUsed << " liters\n";

    // Can't divide by zero, so only show a percent if the timer used water
    if (timerWaterUsed == 0.0) {
        cout << "The timer used no water, so there is no saving to show.\n";
        return;
    }

    double saved = timerWaterUsed - smartWaterUsed;
    double percent = saved / timerWaterUsed * 100.0;

    cout << "Water saved: " << saved << " liters ("
         << (int)(percent + 0.5) << "%)\n";
}

// T06: saves the summary and one row per day to irrigation_results.csv - Claire
void ResultsManager::saveResultsToCSV() {
    cout << "\n===== SAVE RESULTS TO CSV =====\n";

    if (!resultsAreReady()) {
        cout << "Nothing was saved.\n";
        return;
    }

    ofstream file("irrigation_results.csv");
    if (!file) {
        cout << "Error: could not create irrigation_results.csv.\n";
        cout << "Close it if it is open in Excel and try again.\n";
        return;
    }

    double saved = timerWaterUsed - smartWaterUsed;
    double percent = 0.0;
    if (timerWaterUsed > 0.0) {
        percent = saved / timerWaterUsed * 100.0;
    }

    // Summary of both controllers
    file << "Simulation Days," << timerDays << "\n";
    file << "Controller,Water Used (liters)\n";
    file << "Timer," << timerWaterUsed << "\n";
    file << "Smart," << smartWaterUsed << "\n";
    file << "Saved," << saved << "\n";
    file << "Percent Saved," << percent << "\n";

    // One row per day from the garden simulation
    file << "\nDay,Rain (mm),Rain Tomorrow,Soil Moisture No Watering (%)\n";

    for (int day = 1; day <= simulation->getSimulationDays(); day++) {
        file << day << "," << simulation->getRainfallOnDay(day) << ",";

        if (simulation->isRainExpectedOnDay(day)) {
            file << "Yes,";
        } else {
            file << "No,";
        }

        if (simulation->hasMoistureResults()) {
            file << simulation->getMoistureOnDay(day) << "\n";
        } else {
            file << "Not run\n";   // option 1 has not been run for this rain
        }
    }

    file.close();
    cout << "Results saved to irrigation_results.csv\n";
}

// Stores the timer controller's water total and number of days - Claire
void ResultsManager::setTimerResult(double liters, int days) {
    timerWaterUsed = liters;
    timerDays = days;
    timerDone = true;
}

// Stores the smart controller's water total and which rain it used - Claire
void ResultsManager::setSmartResult(double liters, int days) {
    smartWaterUsed = liters;
    smartDays = days;
    smartDone = true;
    smartRunNumber = simulation->getRunNumber();
}

// Forgets both results (used when the settings change) - Claire
void ResultsManager::clearAllResults() {
    timerDone = false;
    smartDone = false;
}

// Connects the garden simulation so results can use its daily data - Claire
void ResultsManager::setSimulation(GardenSimulation* sim) {
    simulation = sim;
}
