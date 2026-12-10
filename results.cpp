// Smart Irrigation Controller - Final Project
// File: results.cpp
// Owner: Claire Kwon
// Purpose: Compares timer and smart water usage and saves all results to a CSV file.
// Final revision: Nyesha Sinha - corrected percentage rounding
// and improved function documentation.

#include <iostream>
#include <fstream>
#include <cmath>
#include "results.h"

using namespace std;

// Initializes the results manager with no completed controller results.
// Water usage is measured in liters and simulation duration in days.
// Author: Claire Kwon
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

// Checks that both controller results exist, match in duration,
// and use the current rainfall simulation.
// Returns true if results are ready; false otherwise.
// Prints instructions when results are not ready.
// Author: Claire Kwon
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

// T05: Compares timer and smart controller water consumption.
// Displays total water usage, water saved in liters,
// and percentage savings rounded to the nearest whole percent.
// Author: Claire Kwon
void ResultsManager::compareWaterUsage() {
    cout << "\n===== WATER USAGE COMPARISON =====\n";

    if (!resultsAreReady()) {
        return;
    }

    cout << "Simulation length: " << timerDays << " days\n";
    cout << "Timer controller: " << timerWaterUsed << " liters\n";
    cout << "Smart controller: " << smartWaterUsed << " liters\n";

    // Prevent division by zero when the timer used no water.
    if (timerWaterUsed == 0.0) {
        cout << "The timer used no water, so there is no saving to show.\n";
        return;
    }

    double saved = timerWaterUsed - smartWaterUsed;
    double percent = saved / timerWaterUsed * 100.0;

    // Correctly round both positive and negative percentages.
    cout << "Water saved: " << saved << " liters ("
         << std::round(percent) << "%)\n";
}

// T06: Exports controller results and daily simulation data
// to irrigation_results.csv.
// Water usage: liters.
// Rainfall: millimeters.
// Soil moisture: percent.
// Author: Claire Kwon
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

    // Summary of both controllers.
    file << "Simulation Days," << timerDays << "\n";
    file << "Controller,Water Used (liters)\n";
    file << "Timer," << timerWaterUsed << "\n";
    file << "Smart," << smartWaterUsed << "\n";
    file << "Saved," << saved << "\n";
    file << "Percent Saved," << percent << "\n";

    // One row per day from the garden simulation.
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
            file << "Not run\n";
        }
    }

    file.close();
    cout << "Results saved to irrigation_results.csv\n";
}

// Stores the completed timer controller results.
// Parameters:
//   liters - total water consumed in liters.
//   days - simulation duration in days.
// Author: Claire Kwon
void ResultsManager::setTimerResult(double liters, int days) {
    timerWaterUsed = liters;
    timerDays = days;
    timerDone = true;
}

// Stores the completed smart controller results and rainfall run number.
// Parameters:
//   liters - total water consumed in liters.
//   days - simulation duration in days.
// Author: Claire Kwon
void ResultsManager::setSmartResult(double liters, int days) {
    smartWaterUsed = liters;
    smartDays = days;
    smartDone = true;
    smartRunNumber = simulation->getRunNumber();
}

// Invalidates previous controller results when settings change.
// Both controllers must be rerun before comparing or exporting results.
// Author: Claire Kwon
void ResultsManager::clearAllResults() {
    timerDone = false;
    smartDone = false;
}

// Connects the results manager to the garden simulation.
// Parameter: sim - pointer to the existing GardenSimulation object.
// Author: Claire Kwon
void ResultsManager::setSimulation(GardenSimulation* sim) {
    simulation = sim;
}
