// Smart Irrigation Controller - Iteration 4
// File: main.cpp
// Owner: Nyesha Sinha
// Purpose: Provides the main menu and integrates all classes.

#include <iostream>
#include <sstream>
#include <string>
#include "controller.h"
#include "simulation.h"
#include "results.h"

using namespace std;

// Displays the available menu options - Nyesha
void showMenu() {
    cout << "\n===== SMART IRRIGATION CONTROLLER =====\n";
    cout << "1. Run Soil Moisture Simulation\n";
    cout << "2. Run Rainfall Simulation\n";
    cout << "3. Run Timer Controller\n";
    cout << "4. Run Smart Controller\n";
    cout << "5. Compare Water Usage\n";
    cout << "6. Save Results to CSV\n";
    cout << "7. Change Settings\n";
    cout << "0. Exit\n";
    cout << "Enter your choice: ";
}

// Validates the entire menu input - Nyesha
bool readMenuChoice(int& choice) {
    string line;

    if (!getline(cin, line)) {
        return false;
    }

    istringstream input(line);
    char extra;

    return (input >> choice) && !(input >> extra);
}

// Controls program execution and class integration - Nyesha
int main() {
    IrrigationController controller;
    GardenSimulation simulation;
    ResultsManager results;

    results.setSimulation(&simulation);

    while (true) {
        showMenu();

        int choice;

        if (!readMenuChoice(choice)) {
            if (cin.eof()) {
                cout << "\nExiting program...\n";
                return 0;
            }

            cout << "Invalid input. Enter a whole number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                simulation.simulateSoilMoisture();
                break;

            case 2:
                // Results made from older rain are marked outdated by ResultsManager
                simulation.simulateRainfall();
                break;

            case 3:
                if (controller.runTimerController()) {
                    results.setTimerResult(
                        controller.getTimerWaterUsed(),
                        controller.getTimerDays()
                    );
                }
                break;

            case 4:
                if (controller.runSmartController(simulation)) {
                    results.setSmartResult(
                        controller.getSmartWaterUsed(),
                        controller.getSmartDays()
                    );
                }
                break;

            case 5:
                results.compareWaterUsage();
                break;

            case 6:
                results.saveResultsToCSV();
                break;

            case 7:
                if (controller.changeSettings()) {
                    results.clearAllResults();
                }
                break;

            case 0:
                cout << "Exiting program...\n";
                return 0;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
}