// Smart Irrigation Controller - Iteration 4
// File: controller.cpp
// Owner: Nyesha Sinha
// Purpose: Implements timer, smart controller, and settings.

#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include "controller.h"

using namespace std;

// Validates a complete numeric input line - Nyesha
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

// Initializes default controller settings - Nyesha
IrrigationController::IrrigationController() {
    moistureThreshold = 30.0;
    wateringInterval = 2;
    waterPerSession = 5.0;
    timerWaterUsed = 0.0;
    smartWaterUsed = 0.0;
    timerDays = 0;
    smartDays = 0;
}

// Runs the traditional timer controller - Nyesha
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

// Runs moisture-based smart irrigation - Nyesha
bool IrrigationController::runSmartController(
    GardenSimulation& simulation) {

    cout << "\n===== SMART CONTROLLER =====\n";

    if (!simulation.hasSimulationData()) {
        cout << "No rainfall data available. "
             << "Run the rainfall simulation first.\n";
        return false;
    }

    int days = simulation.getSimulationDays();
    double currentMoisture = 50.0;
    double totalWater = 0.0;
    int wateringDays = 0;

    cout << "Moisture threshold: "
         << moistureThreshold << "%\n";

    cout << "Water per session: "
         << waterPerSession << " liters\n\n";

    cout << "Day\tRain (mm)\tMoisture (%)\tWatering\n";

    for (int day = 1; day <= days; day++) {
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

// Displays and validates configurable settings - Nyesha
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

            if (!readNumber(value) || value < 0 || value > 100) {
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
                || value > 1000) {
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

    timerWaterUsed = 0.0;
    smartWaterUsed = 0.0;
    timerDays = 0;
    smartDays = 0;

    cout << "Settings updated successfully!\n";
    cout << "Rerun both controllers to update results.\n";

    return true;
}

// Returns total timer water usage - Nyesha
double IrrigationController::getTimerWaterUsed() const {
    return timerWaterUsed;
}

// Returns total smart water usage - Nyesha
double IrrigationController::getSmartWaterUsed() const {
    return smartWaterUsed;
}

// Returns the completed timer simulation duration - Nyesha
int IrrigationController::getTimerDays() const {
    return timerDays;
}

// Returns the completed smart simulation duration - Nyesha
int IrrigationController::getSmartDays() const {
    return smartDays;
}