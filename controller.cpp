// Smart Irrigation Controller - Final Project
// File: controller.cpp
// Owner: Nyesha Sinha
// Purpose: Implements timer, smart controller, and settings.

#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include "controller.h"

using namespace std;

// Default controller settings and input limits.
namespace {
    constexpr double DEFAULT_MOISTURE_THRESHOLD = 30.0; // Percent
    constexpr int DEFAULT_WATERING_INTERVAL = 2;        // Days
    constexpr double DEFAULT_WATER_PER_SESSION = 5.0;  // Liters
    constexpr double INITIAL_SOIL_MOISTURE = 50.0;     // Percent
    constexpr double MIN_MOISTURE_THRESHOLD = 0.0;     // Percent
    constexpr double MAX_MOISTURE_THRESHOLD = 100.0;   // Percent
    constexpr double MAX_WATER_PER_SESSION = 1000.0;   // Liters
}

// Validates a complete numeric input line.
// Parameter: value - reference to the numeric variable being read.
// Returns: true if the input is valid and finite; false otherwise.
// Author: Nyesha Sinha
template <typename T>
static bool readNumber(T& value) {
    string line;

    if (!getline(cin, line)) {
        return false;
    }

    istringstream input(line);
    char extra;

    if (!(input >> value) || (input >> extra)) {
        return false;
    }

    return isfinite(static_cast<double>(value));
}

// Initializes default controller settings and clears previous results.
// Moisture is measured in percent, intervals in days,
// and water usage in liters.
// Author: Nyesha Sinha
IrrigationController::IrrigationController() {
    moistureThreshold = DEFAULT_MOISTURE_THRESHOLD;
    wateringInterval = DEFAULT_WATERING_INTERVAL;
    waterPerSession = DEFAULT_WATER_PER_SESSION;
    timerWaterUsed = 0.0;
    smartWaterUsed = 0.0;
    timerDays = 0;
    smartDays = 0;
}

// Runs the traditional timer controller for a user-selected duration.
// Watering occurs at fixed intervals regardless of rainfall or moisture.
// Returns: true if the simulation completes; false for invalid input.
// Total water usage is measured in liters.
// Author: Nyesha Sinha
bool IrrigationController::runTimerController() {
    int days;
    double totalWater = 0.0;

    cout << "\n===== TIMER CONTROLLER =====\n";
    cout << "Enter number of simulation days: ";

    if (!readNumber(days) || days <= 0 || days > MAX_DAYS) {
        cout << "Invalid number of days. Enter 1 to "
             << MAX_DAYS << ".\n";
        return false;
    }

    cout << "\nWatering every " << wateringInterval
         << " days.\n";

    for (int day = 1; day <= days; day++) {
        if (day % wateringInterval == 0) {
            totalWater += waterPerSession;

            cout << "Day " << day
                 << ": Watering - "
                 << waterPerSession << " liters\n";
        } else {
            cout << "Day " << day
                 << ": No watering\n";
        }
    }

    timerWaterUsed = totalWater;
    timerDays = days;

    cout << "\nTotal water used: "
         << timerWaterUsed << " liters\n";

    return true;
}

// Runs the moisture-based smart irrigation controller.
// Parameter: simulation - GardenSimulation object containing rainfall data.
// Watering occurs when moisture is below the threshold and
// no rainfall is expected the following day.
// Returns: true if the simulation completes; false if rainfall data is missing.
// Moisture is measured in percent, rainfall in mm, and water in liters.
// Author: Nyesha Sinha
bool IrrigationController::runSmartController(
    GardenSimulation& simulation) {

    cout << "\n===== SMART CONTROLLER =====\n";

    if (!simulation.hasSimulationData()) {
        cout << "No rainfall data available. "
             << "Run the rainfall simulation first.\n";
        return false;
    }

    int days = simulation.getSimulationDays();
    double currentMoisture = INITIAL_SOIL_MOISTURE;
    double totalWater = 0.0;
    int wateringDays = 0;

    cout << "Moisture threshold: "
         << moistureThreshold << "%\n";

    cout << "Water per session: "
         << waterPerSession << " liters\n\n";

    cout << "Day\tRain (mm)\tMoisture (%)\tWatering\n";

    for (int day = 1; day <= days; day++) {
        // Check the rainfall forecast before deciding whether to water.
        bool rainTomorrow =
            simulation.isRainExpectedOnDay(day);

        bool shouldWater =
            currentMoisture < moistureThreshold
            && !rainTomorrow;

        double waterToday = 0.0;

        if (shouldWater) {
            waterToday = waterPerSession;
            totalWater += waterToday;
            wateringDays++;
        }

        // Update soil moisture using the simulation's water balance model.
        currentMoisture = simulation.nextMoisture(
            currentMoisture, day, waterToday
        );

        cout << day << "\t"
             << simulation.getRainfallOnDay(day) << "\t\t"
             << currentMoisture << "\t\t"
             << (shouldWater ? "Yes" : "No") << "\n";
    }

    smartWaterUsed = totalWater;
    smartDays = days;

    cout << "\nWatering days: " << wateringDays
         << " of " << days << "\n";

    cout << "Total water used: "
         << smartWaterUsed << " liters\n";

    cout << "Final soil moisture: "
         << currentMoisture << "%\n";

    return true;
}

// Displays and validates configurable controller settings.
// Moisture threshold: 0-100 percent.
// Watering interval: 1-MAX_DAYS days.
// Water per session: greater than 0 and up to 1000 liters.
// Returns: true if a setting is updated successfully;
// false for invalid input or cancellation.
// Previous results are cleared after a successful settings change.
// Author: Nyesha Sinha
bool IrrigationController::changeSettings() {
    int choice;

    cout << "\n===== CHANGE SETTINGS =====\n";

    cout << "Current moisture threshold: "
         << moistureThreshold << "%\n";

    cout << "Current watering interval: "
         << wateringInterval << " days\n";

    cout << "Current water per session: "
         << waterPerSession << " liters\n";

    cout << "\n1. Change moisture threshold\n";
    cout << "2. Change watering interval\n";
    cout << "3. Change water per session\n";
    cout << "0. Return to main menu\n";
    cout << "Enter your choice: ";

    if (!readNumber(choice)) {
        cout << "Invalid input.\n";
        return false;
    }

    switch (choice) {
        case 1: {
            double value;

            cout << "Enter new moisture threshold (0-100): ";

            if (!readNumber(value)
                || value < MIN_MOISTURE_THRESHOLD
                || value > MAX_MOISTURE_THRESHOLD) {
                cout << "Invalid threshold.\n";
                return false;
            }

            moistureThreshold = value;
            break;
        }

        case 2: {
            int value;

            cout << "Enter new watering interval (days): ";

            if (!readNumber(value) || value <= 0
                || value > MAX_DAYS) {
                cout << "Invalid interval. Enter 1 to "
                     << MAX_DAYS << ".\n";
                return false;
            }

            wateringInterval = value;
            break;
        }

        case 3: {
            double value;

            cout << "Enter new water per session (liters): ";

            if (!readNumber(value) || value <= 0
                || value > MAX_WATER_PER_SESSION) {
                cout << "Invalid amount. Enter a positive "
                     << "amount up to 1000 liters.\n";
                return false;
            }

            waterPerSession = value;
            break;
        }

        case 0:
            cout << "Returning to main menu.\n";
            return false;

        default:
            cout << "Invalid choice.\n";
            return false;
    }

    // Clear previous results so comparisons use the updated settings.
    timerWaterUsed = 0.0;
    smartWaterUsed = 0.0;
    timerDays = 0;
    smartDays = 0;

    cout << "Settings updated successfully!\n";
    cout << "Rerun both controllers to update results.\n";

    return true;
}

// Returns the total timer controller water usage in liters.
// Author: Nyesha Sinha
double IrrigationController::getTimerWaterUsed() const {
    return timerWaterUsed;
}

// Returns the total smart controller water usage in liters.
// Author: Nyesha Sinha
double IrrigationController::getSmartWaterUsed() const {
    return smartWaterUsed;
}

// Returns the completed timer simulation duration in days.
// Author: Nyesha Sinha
int IrrigationController::getTimerDays() const {
    return timerDays;
}

// Returns the completed smart simulation duration in days.
// Author: Nyesha Sinha
int IrrigationController::getSmartDays() const {
    return smartDays;
}