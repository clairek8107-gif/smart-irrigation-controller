
#include <iostream>
#include <limits>
#include "controller.h"

using namespace std;

IrrigationController::IrrigationController() {
    moistureThreshold = 30.0;
    wateringInterval = 2;
    waterPerSession = 5.0;
    timerWaterUsed = 0.0;
    smartWaterUsed = 0.0;
}

void IrrigationController::runTimerController() {
    int days;
    double totalWater = 0.0;

    cout << "\n===== TIMER CONTROLLER =====\n";
    cout << "Enter number of simulation days: ";
    cin >> days;

   if (cin.fail() || days <= 0 || days > MAX_DAYS) {
    cout << "Invalid number of days. Enter 1 to "
         << MAX_DAYS << ".\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return;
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

    cout << "\nTotal water used: "
         << totalWater << " liters\n";
         timerWaterUsed = totalWater;
}


void IrrigationController::runSmartController(GardenSimulation& simulation) {
    cout << "\n===== SMART CONTROLLER =====\n";

    if (!simulation.hasSimulationData()) {
        cout << "No rainfall data available. Run the rainfall simulation first.\n";
        return;
    }

    int days = simulation.getSimulationDays();
    double currentMoisture = 50.0;
    double totalWater = 0.0;
    int wateringDays = 0;

    cout << "Moisture threshold: " << moistureThreshold << "%\n";
    cout << "Water per session: " << waterPerSession << " liters\n\n";

    cout << "Day\tRain (mm)\tMoisture (%)\tWatering\n";

    for (int day = 1; day <= days; day++) {
        bool rainTomorrow = simulation.isRainExpectedOnDay(day);
        bool shouldWater = currentMoisture < moistureThreshold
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

    cout << "\nWatering days: " << wateringDays
         << " of " << days << "\n";
    cout << "Total water used: " << totalWater
         << " liters\n";
    cout << "Final soil moisture: " << currentMoisture
         << "%\n";
         smartWaterUsed = totalWater;
}



void IrrigationController::changeSettings() {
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

    if (!(cin >> choice)) {
        cout << "Invalid input.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    switch (choice) {
        case 1: {
            double value;
            cout << "Enter new moisture threshold (0-100): ";
            if (!(cin >> value) || value < 0 || value > 100) {
                cout << "Invalid threshold.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return;
            }
            moistureThreshold = value;
            break;
        }
        case 2: {
            int value;
            cout << "Enter new watering interval (days): ";
            if (!(cin >> value) || value <= 0) {
                cout << "Invalid interval.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return;
            }
            wateringInterval = value;
            break;
        }
        case 3: {
            double value;
            cout << "Enter new water per session (liters): ";
            if (!(cin >> value) || value <= 0) {
                cout << "Invalid amount.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return;
            }
            waterPerSession = value;
            break;
        }
        case 0:
            cout << "Returning to main menu.\n";
            return;
        default:
            cout << "Invalid choice.\n";
            return;
    }

    cout << "Settings updated successfully!\n";
    }

double IrrigationController::getTimerWaterUsed() const {
    return timerWaterUsed;
}

double IrrigationController::getSmartWaterUsed() const {
    return smartWaterUsed;
}

