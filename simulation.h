// Smart Irrigation Controller - Iteration 4
// File: simulation.h
// Owner: Claire Kwon
// Purpose: Defines the garden simulation class (rainfall and soil moisture).

#ifndef SIMULATION_H
#define SIMULATION_H

const int MAX_DAYS = 365;

class GardenSimulation {
private:
    double soilMoisture;
    bool rainExpected;
    int simulationDays;

    int rainfall[MAX_DAYS];       // mm of rain on each day
    double moisture[MAX_DAYS];    // soil moisture (%) at the end of each day
    bool hasData;                 // true after the rainfall simulation runs
    bool hasMoistureData;         // true after the soil moisture simulation runs
    int runNumber;                // goes up by one each time new rain is made

public:
    GardenSimulation();

    void simulateSoilMoisture();
    void simulateRainfall();

    double getSoilMoisture() const;
    bool isRainExpected() const;

    // Daily data used by the controllers and results (day 1 is the first day)
    bool hasSimulationData() const;
    bool hasMoistureResults() const;
    int getRunNumber() const;
    int getSimulationDays() const;
    int getRainfallOnDay(int day) const;
    bool isRainExpectedOnDay(int day) const;
    double getMoistureOnDay(int day) const;
    double nextMoisture(double currentMoisture, int day, double waterLiters) const;
};

#endif
