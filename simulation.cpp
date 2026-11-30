// Smart Irrigation Controller - Iteration 4
// File: simulation.cpp
// Owner: Claire Kwon
// Purpose: Makes daily rainfall and shows how soil moisture changes over time.

#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <cstdlib>
#include "simulation.h"

using namespace std;

// Reads one whole line and checks it is a single number with nothing after it - Claire
// Returns false for letters, "12abc", decimals in place of whole numbers, or closed input.
// Sets wasBlank to true if the user only pressed Enter.
template <typename T>
static bool readWholeLineNumber(T& value, bool& wasBlank) {
    string line;
    wasBlank = false;

    if (!getline(cin, line)) {
        return false;
    }

    if (line.find_first_not_of(" \t\r") == string::npos) {
        wasBlank = true;
        return false;
    }

    istringstream input(line);
    char extra;

    if (!(input >> value) || (input >> extra)) {
        return false;
    }

    return isfinite(static_cast<double>(value));
}

// Sets the starting values before any simulation is run - Claire
GardenSimulation::GardenSimulation() {
    soilMoisture = 50.0;
    rainExpected = false;
    simulationDays = 30;
    hasData = false;
    hasMoistureData = false;
    runNumber = 0;

    for (int i = 0; i < MAX_DAYS; i++) {
        rainfall[i] = 0;
        moisture[i] = 0.0;
    }
}

// T02: makes random rainfall for each day (25% chance, 2 to 15 mm) - Claire
void GardenSimulation::simulateRainfall() {
    int days;
    bool wasBlank;

    cout << "\n===== RAINFALL SIMULATION =====\n";
    cout << "Enter number of simulation days (1-" << MAX_DAYS
         << ", 30 or more recommended): ";

    if (!readWholeLineNumber(days, wasBlank) || days <= 0 || days > MAX_DAYS) {
        cout << "Invalid number of days. Enter a whole number from 1 to "
             << MAX_DAYS << ".\n";
        if (hasData) {
            cout << "The previous rainfall data was kept.\n";
        }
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
        moisture[i] = 0.0;
    }

    hasData = true;
    hasMoistureData = false;   // old moisture values no longer match the new rain
    runNumber++;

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

    double start;
    bool wasBlank;

    cout << "\nEnter starting soil moisture (0-100 %, press Enter for 50): ";

    if (!readWholeLineNumber(start, wasBlank)) {
        if (!wasBlank) {
            cout << "Invalid moisture. Enter a number from 0 to 100.\n";
            return;
        }
        start = 50.0;
    } else if (start < 0.0 || start > 100.0) {
        cout << "Invalid moisture. Enter a number from 0 to 100.\n";
        return;
    }

    double current = start;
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

// Returns which rainfall run the current data comes from (0 = none yet) - Claire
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
    if (!isfinite(currentMoisture)) {
        currentMoisture = 0.0;
    }
    if (!isfinite(waterLiters) || waterLiters < 0.0) {
        waterLiters = 0.0;
    }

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
