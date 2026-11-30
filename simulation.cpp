// Smart Irrigation Controller - Iteration 4
// File: simulation.cpp
// Owner: Claire Kwon
// Purpose: Makes daily rainfall and shows how soil moisture changes over time.

#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>
#include "simulation.h"

using namespace std;

// Reads one line and checks that it is exactly one whole number - Claire
// "abc", "12abc" and "3.5" are all rejected.
static bool readWholeNumber(int& value) {
    string line;
    if (!getline(cin, line)) {
        return false;
    }

    stringstream input(line);
    char extra;
    return (input >> value) && !(input >> extra);
}

// Sets the starting values before any simulation is run - Claire
GardenSimulation::GardenSimulation() {
    soilMoisture = 50.0;
    rainExpected = false;
    simulationDays = 30;
    hasData = false;
    hasMoistureData = false;
    runNumber = 0;
}

// T02: makes random rainfall for each day (25% chance, 2 to 15 mm) - Claire
void GardenSimulation::simulateRainfall() {
    int days;

    cout << "\n===== RAINFALL SIMULATION =====\n";
    cout << "Enter number of simulation days (1-" << MAX_DAYS
         << ", 30 or more recommended): ";

    if (!readWholeNumber(days) || days < 1 || days > MAX_DAYS) {
        cout << "Invalid number of days. Enter a whole number from 1 to "
             << MAX_DAYS << ".\n";
        return;
    }

    simulationDays = days;

    // Same starting number every time, so every run gives the same rain
    srand(2140);

    for (int i = 0; i < days; i++) {
        if (rand() % 100 < 25) {
            rainfall[i] = 2 + rand() % 14;
        } else {
            rainfall[i] = 0;
        }
    }

    hasData = true;
    hasMoistureData = false;   // old moisture values do not match the new rain
    runNumber++;               // lets the results know the rain has changed

    int rainyDays = 0;
    int totalRain = 0;

    cout << "\nDay\tRain (mm)\tRain tomorrow?\n";
    for (int day = 1; day <= days; day++) {
        cout << day << "\t" << getRainfallOnDay(day) << "\t\t";
        if (isRainExpectedOnDay(day)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }

        if (getRainfallOnDay(day) > 0) {
            rainyDays++;
            totalRain += getRainfallOnDay(day);
        }
    }

    rainExpected = isRainExpectedOnDay(days);

    cout << "\nRainy days: " << rainyDays << " of " << days << "\n";
    cout << "Total rainfall: " << totalRain << " mm\n";
}

// T01: shows how soil moisture changes each day with rain and no watering - Claire
void GardenSimulation::simulateSoilMoisture() {
    cout << "\n===== SOIL MOISTURE SIMULATION =====\n";

    // Moisture depends on rain, so make the rain first if needed
    if (!hasData) {
        cout << "No rainfall data yet. Running the rainfall simulation first.\n";
        simulateRainfall();
        if (!hasData) {
            cout << "Soil moisture simulation cancelled.\n";
            return;
        }
    }

    // Ask for the starting moisture. Pressing Enter uses 50%.
    cout << "\nEnter starting soil moisture (0-100 %, press Enter for 50): ";

    string line;
    if (!getline(cin, line)) {
        return;
    }

    double current = 50.0;
    if (line != "") {
        stringstream input(line);
        char extra;
        if (!(input >> current) || (input >> extra)
            || current < 0.0 || current > 100.0) {
            cout << "Invalid moisture. Enter a number from 0 to 100.\n";
            return;
        }
    }

    int dryDays = 0;

    cout << "\nStarting moisture: " << current << "% (no watering)\n";
    cout << "\nDay\tRain (mm)\tMoisture (%)\tStatus\n";

    for (int day = 1; day <= simulationDays; day++) {
        current = nextMoisture(current, day, 0.0);
        moisture[day - 1] = current;

        cout << day << "\t" << getRainfallOnDay(day) << "\t\t" << current << "\t\t";
        if (current < 30.0) {
            cout << "Dry\n";
            dryDays++;
        } else {
            cout << "OK\n";
        }
    }

    soilMoisture = current;
    hasMoistureData = true;

    cout << "\nDry days (below 30%): " << dryDays << " of " << simulationDays << "\n";
    cout << "Final moisture: " << soilMoisture << "%\n";
}

// Returns the soil moisture at the end of the last soil simulation - Claire
double GardenSimulation::getSoilMoisture() const {
    return soilMoisture;
}

// Returns whether rain is expected after the last simulated day - Claire
bool GardenSimulation::isRainExpected() const {
    return rainExpected;
}

// Returns true once rainfall data exists - Claire
bool GardenSimulation::hasSimulationData() const {
    return hasData;
}

// Returns true if the soil moisture values match the current rainfall - Claire
bool GardenSimulation::hasMoistureResults() const {
    return hasMoistureData;
}

// Returns how many times rainfall has been made (0 = never) - Claire
int GardenSimulation::getRunNumber() const {
    return runNumber;
}

// Returns the number of days in the current rainfall data - Claire
int GardenSimulation::getSimulationDays() const {
    return simulationDays;
}

// Returns mm of rain on a day, or 0 for a day that does not exist - Claire
int GardenSimulation::getRainfallOnDay(int day) const {
    if (!hasData || day < 1 || day > simulationDays) {
        return 0;
    }
    return rainfall[day - 1];
}

// T02 forecast: returns true if it rains on the next day - Claire
bool GardenSimulation::isRainExpectedOnDay(int day) const {
    return getRainfallOnDay(day + 1) > 0;
}

// Returns soil moisture (%) on a day, or 0 if there is no moisture data - Claire
double GardenSimulation::getMoistureOnDay(int day) const {
    if (!hasMoistureData || day < 1 || day > simulationDays) {
        return 0.0;
    }
    return moisture[day - 1];
}

// T01 model: moisture at the end of a day, kept between 0% and 100% - Claire
// Loses 6% to drying, gains 1% per mm of rain and 3% per liter of water.
double GardenSimulation::nextMoisture(double currentMoisture, int day,
                                      double waterLiters) const {
    double result = currentMoisture - 6.0
                  + getRainfallOnDay(day) * 1.0
                  + waterLiters * 3.0;

    if (result < 0.0) {
        result = 0.0;
    }
    if (result > 100.0) {
        result = 100.0;
    }
    return result;
}
