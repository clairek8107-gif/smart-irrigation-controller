# Smart Irrigation Controller

## Project Overview

This project is a C++ smart irrigation controller that simulates garden watering based on soil moisture and expected rainfall. It compares a smart watering system with a traditional timer-based controller to show how much water the smart controller can save.

The program uses a text-based menu and simulated data, so no physical hardware is required.

## Team Members

- Claire Kwon — Project Leader (Iteration 4), Soil Moisture and Rainfall Simulation, Water Usage Comparison, CSV Export
- Nyesha Sinha — Timer Controller, Smart Controller, Change Settings, Main Menu and Integration

## Features

All menu options are implemented (Iteration 4).

| Option | Feature | What it does |
|---|---|---|
| 1 | Soil Moisture Simulation | Shows daily soil moisture with rain and no watering. Asks for a starting moisture (0–100 %, Enter = 50 %). Runs the rainfall simulation first if there is no rain data yet. |
| 2 | Rainfall Simulation | Makes 1–365 days of rain (25 % chance per day, 2–15 mm) and a "rain tomorrow?" forecast. Uses a fixed seed, so results can be repeated. |
| 3 | Timer Controller | Waters every *N* days (default 2) with a fixed amount (default 5 L). |
| 4 | Smart Controller | Waters only when moisture is below the threshold (default 30 %) **and** no rain is expected tomorrow. Needs rainfall data. |
| 5 | Compare Water Usage | Shows timer vs. smart water use, liters saved and percent saved. |
| 6 | Save Results to CSV | Writes `irrigation_results.csv`: a summary and one row per day (rain, forecast, soil moisture). |
| 7 | Change Settings | Changes moisture threshold, watering interval or water per session. Old results are cleared. |
| 0 | Exit | Ends the program. |

### Input checking

- Every number is read as a whole line: letters (`abc`), mixed input (`12abc`), negative numbers and out-of-range values are rejected with a message, and the menu is shown again.
- Closing the input (Ctrl+D / Ctrl+Z) exits the program safely.
- Compare (5) and Save (6) only run when both controllers have been run **for the same number of days** and the smart controller used the **current** rainfall data. Otherwise the program says what to rerun.
- A smart controller result of 0 liters is a valid result and can be compared and saved.

## File Structure

| File | Owner | Contents |
|---|---|---|
| `main.cpp` | Nyesha | Main menu, input of the menu choice, connects all classes |
| `controller.h/.cpp` | Nyesha | `IrrigationController`: timer controller, smart controller, settings |
| `simulation.h/.cpp` | Claire | `GardenSimulation`: rainfall, soil moisture, daily data and moisture model |
| `results.h/.cpp` | Claire | `ResultsManager`: water usage comparison and CSV export |
| `docs/` | Both | Iteration reports (PDF) and Project Plan (Excel) |

## Build Instructions

Requirements:
- C++17 compiler (g++)
- Terminal or VS Code

Compile (no warnings expected):

```bash
g++ -std=c++17 -Wall -Wextra main.cpp controller.cpp simulation.cpp results.cpp -o irrigation
```

Run:

```bash
./irrigation
```

On Windows without g++, the same commands work inside WSL (Ubuntu).

## Example Use

A typical run: make 30 days of rain, run both controllers for 30 days, compare, and save.

```
Enter your choice: 2
Enter number of simulation days (1-365, 30 or more recommended): 30
...
Rainy days: 5 of 30
Total rainfall: 40 mm

Enter your choice: 3
Enter number of simulation days: 30
...
Total water used: 75 liters

Enter your choice: 4
...
Watering days: 8 of 30
Total water used: 40 liters

Enter your choice: 5
===== WATER USAGE COMPARISON =====
Simulation length: 30 days
Timer controller: 75 liters
Smart controller: 40 liters
Water saved: 35 liters (47%)

Enter your choice: 6
Results saved to irrigation_results.csv (summary and 30 daily rows)

Enter your choice: 0
Exiting program...
```

## Known Limitations

- Rainfall uses a fixed random seed (2140), so every run with the same number of days gives the same rain. This makes testing repeatable but is not real weather.
- The timer controller asks for its own number of days. It must match the rainfall days before results can be compared.
- The smart controller always starts at 50 % moisture; the starting moisture entered in option 1 only affects the soil moisture simulation.
- The moisture model is simple: −6 % per day, +1 % per mm of rain, +3 % per liter of water, limited to 0–100 %.
- The CSV file is overwritten each time it is saved. If it is open in Excel, saving fails with a message.
