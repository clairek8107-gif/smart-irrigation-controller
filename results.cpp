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

// Checks that both results exist, cover the same days and are up to date - Claire
// If not, reason is set to a message for the user.
bool ResultsManager::resultsAreReady(string& reason) const {
    if (!timerDone || !smartDone) {
        reason = "Run both the timer controller (3) and smart controller (4) first.";
        return false;
    }
    if (timerDays != smartDays) {
        reason = "Simulation durations must match. Timer ran "
               + to_string(timerDays) + " days, smart ran "
               + to_string(smartDays) + " days. Rerun the timer controller with "
               + to_string(smartDays) + " days.";
        return false;
    }
    if (simulation != nullptr && smartRunNumber != simulation->getRunNumber()) {
        reason = "The rainfall data changed after the smart controller ran. "
                 "Rerun the smart controller (4).";
        return false;
    }
    return true;
}

// Returns the percent of water saved, or 0 when the timer used no water - Claire
double ResultsManager::percentSaved() const {
    if (timerWaterUsed <= 0.0) {
        return 0.0;
    }
    return (timerWaterUsed - smartWaterUsed) / timerWaterUsed * 100.0;
}

// T05: shows how much water the smart controller saved compared to the timer - Claire
void ResultsManager::compareWaterUsage() {
    cout << "\n===== WATER USAGE COMPARISON =====\n";

    string reason;
    if (!resultsAreReady(reason)) {
        cout << reason << "\n";
        return;
    }

    double saved = timerWaterUsed - smartWaterUsed;

    cout << "Simulation length: " << timerDays << " days\n";
    cout << "Timer controller: " << timerWaterUsed << " liters\n";
    cout << "Smart controller: " << smartWaterUsed << " liters\n";

    if (timerWaterUsed == 0.0 && smartWaterUsed == 0.0) {
        cout << "Neither controller used any water, so there is nothing to save.\n";
    } else if (timerWaterUsed == 0.0) {
        cout << "The timer used no water, so the smart controller used "
             << smartWaterUsed << " liters more.\n";
    } else if (saved >= 0.0) {
        cout << "Water saved: " << saved << " liters ("
             << (int)(percentSaved() + 0.5) << "%)\n";
    } else {
        cout << "The smart controller used " << -saved << " liters more ("
             << (int)(-percentSaved() + 0.5) << "% more).\n";
    }
}

// T06: saves the summary and one row per day to irrigation_results.csv - Claire
void ResultsManager::saveResultsToCSV() {
    const string fileName = "irrigation_results.csv";

    cout << "\n===== SAVE RESULTS TO CSV =====\n";

    string reason;
    if (!resultsAreReady(reason)) {
        cout << reason << "\n";
        cout << "Nothing was saved.\n";
        return;
    }

    ofstream file(fileName);
    if (!file) {
        cout << "Error: could not create " << fileName
             << ". Close it if it is open in Excel and try again.\n";
        return;
    }

    // Summary of both controllers
    file << "Summary\n";
    file << "Simulation Days," << timerDays << "\n";
    file << "Controller,Water Used (liters)\n";
    file << "Timer," << timerWaterUsed << "\n";
    file << "Smart," << smartWaterUsed << "\n";
    file << "Saved," << timerWaterUsed - smartWaterUsed << "\n";
    file << "Percent Saved," << percentSaved() << "\n";

    // One row per day from the garden simulation
    if (simulation != nullptr && simulation->hasSimulationData()) {
        bool hasMoisture = simulation->hasMoistureResults();

        file << "\nDay,Rain (mm),Rain Tomorrow,Soil Moisture No Watering (%)\n";

        for (int day = 1; day <= simulation->getSimulationDays(); day++) {
            file << day << "," << simulation->getRainfallOnDay(day) << ",";
            if (simulation->isRainExpectedOnDay(day)) {
                file << "Yes,";
            } else {
                file << "No,";
            }
            if (hasMoisture) {
                file << simulation->getMoistureOnDay(day) << "\n";
            } else {
                file << "Not run\n";
            }
        }
    }

    file.close();
    if (file.fail()) {
        cout << "Error: the results could not be written completely.\n";
        return;
    }

    int rows = 0;
    if (simulation != nullptr && simulation->hasSimulationData()) {
        rows = simulation->getSimulationDays();
    }
    cout << "Results saved to " << fileName << " (summary and "
         << rows << " daily rows)\n";
    if (simulation != nullptr && !simulation->hasMoistureResults()) {
        cout << "Tip: run the soil moisture simulation (1) to include moisture values.\n";
    }
}

// Stores the timer controller's water total and number of days - Claire
void ResultsManager::setTimerResult(double liters, int days) {
    timerWaterUsed = liters;
    timerDays = days;
    timerDone = true;
}

// Stores the smart controller's water total and the rainfall run it used - Claire
void ResultsManager::setSmartResult(double liters, int days) {
    smartWaterUsed = liters;
    smartDays = days;
    smartDone = true;
    if (simulation != nullptr) {
        smartRunNumber = simulation->getRunNumber();
    }
}

// Forgets the smart result (used when the rainfall data changes) - Claire
void ResultsManager::clearSmartResult() {
    smartWaterUsed = 0.0;
    smartDays = 0;
    smartDone = false;
}

// Forgets both results (used when the settings change) - Claire
void ResultsManager::clearAllResults() {
    timerWaterUsed = 0.0;
    timerDays = 0;
    timerDone = false;
    clearSmartResult();
}

// Connects the garden simulation so the CSV can include daily data - Claire
void ResultsManager::setSimulation(GardenSimulation* sim) {
    simulation = sim;
}
