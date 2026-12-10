
# Smart Irrigation Controller

EECE 2140 – Computing Fundamentals  
Team 8 – Final Project

## Project Overview

This project is a C++ smart irrigation controller that simulates garden watering based on soil moisture and expected rainfall. It compares a smart watering system with a traditional timer-based controller to demonstrate potential water savings.

The program uses a text-based menu and simulated data, so no physical hardware is required.


## Team Members

- Claire Kwon — Soil Moisture and Rainfall Simulation, Water Usage Comparison, CSV Export
- Nyesha Sinha — Timer Controller, Smart Controller, Change Settings, Main Menu, Integration, Automated Testing and Final Code Improvements

Project leadership responsibilities rotated between both team members throughout the four development iterations. Both members contributed to project planning, implementation, testing, documentation and integration.


## Features

All menu options are fully implemented.

| Option | Feature | Description |
|---|---|---|
| 1 | Soil Moisture Simulation | Shows daily soil moisture with rain and no watering. Accepts a starting moisture of 0–100%, with a default of 50%. Generates rainfall data if none exists. |
| 2 | Rainfall Simulation | Generates 1–365 days of simulated rainfall and a next-day rainfall forecast using a fixed random seed. |
| 3 | Timer Controller | Waters at fixed intervals using a configurable amount of water. |
| 4 | Smart Controller | Waters when soil moisture is below the threshold and no rain is expected tomorrow. Requires rainfall data. |
| 5 | Compare Water Usage | Displays timer and smart controller water usage, liters saved and percentage saved. |
| 6 | Save Results to CSV | Exports controller results and daily simulation data to irrigation_results.csv. |
| 7 | Change Settings | Changes moisture threshold, watering interval or water per session. Invalidates previous controller results. |
| 0 | Exit | Safely terminates the program. |

## System Design

The program is organized into three classes:

- `GardenSimulation`: Generates rainfall, provides rainfall forecasts and calculates soil moisture.
- `IrrigationController`: Implements timer-based and moisture-based watering strategies and manages configurable settings.
- `ResultsManager`: Validates completed controller results, calculates water savings and exports CSV data.

The main program connects these classes through an interactive menu.

This modular object-oriented design separates simulation, controller logic and results management.

## Simulation Parameters

| Parameter | Default Value | Unit |
|---|---:|---|
| Initial smart controller soil moisture | 50 | % |
| Moisture threshold | 30 | % |
| Timer watering interval | 2 | days |
| Water per session | 5 | liters |
| Daily rainfall probability | 25 | % |
| Rainfall amount on rainy days | 2–15 | mm |
| Daily moisture loss | 6 | percentage points/day |
| Rainfall moisture gain | 1 | percentage point/mm |
| Watering moisture gain | 3 | percentage points/liter |
| Minimum soil moisture | 0 | % |
| Maximum soil moisture | 100 | % |
| Maximum simulation duration | 365 | days |
| Random seed | 2140 | dimensionless |

The moisture threshold, watering interval and water per session can be modified using menu option 7.

### Soil Moisture Model

The daily soil moisture calculation is:

    M_next = M_current - 6 + R + 3W

Where:

- M_current = current soil moisture (%)
- M_next = updated soil moisture (%)
- R = daily rainfall (mm)
- W = irrigation water applied (liters)

The resulting moisture is limited to the range of 0–100%.

The model is a simplified simulation rather than a calibrated physical model of soil behavior.

### Timer Controller

The timer controller waters at fixed intervals regardless of rainfall or soil moisture.

Expected total water usage:

    Total water = floor(days / watering interval) * water per session

For example, a 30-day simulation with a 2-day interval and 5 liters per session uses:

    floor(30 / 2) * 5 = 75 liters

### Smart Controller

The smart controller checks soil moisture and the next-day rainfall forecast before deciding whether to water.

Watering occurs when:

1. Current soil moisture is below the configured threshold.
2. No rainfall is expected the following day.

The controller then updates soil moisture using the daily moisture model.

### Water Savings Calculation

    Water saved = Timer water usage - Smart water usage

    Percentage saved = (Water saved / Timer water usage) * 100

Positive percentages indicate water savings. Negative percentages indicate that the smart controller used more water than the timer controller.

Displayed percentages are rounded to the nearest whole percent. CSV exports retain decimal precision.

Division by zero is prevented when the timer controller uses no water.

## Input Validation and Error Handling

- Numeric inputs are read as complete lines.
- Nonnumeric input such as `abc` and mixed input such as `12abc` are rejected.
- Invalid negative numbers and out-of-range values are rejected.
- Simulation durations must be between 1 and 365 days.
- Moisture thresholds must be between 0 and 100%.
- Watering intervals must be between 1 and 365 days.
- Water per session must be positive and no greater than 1000 liters.
- Closing the input stream exits the program safely.
- Both controllers must complete before comparison or CSV export.
- Controller simulation durations must match.
- The smart controller must use the current rainfall data.
- Changing settings invalidates previous controller results.
- A smart controller result of zero liters is valid.

## Repository Structure

| File or Directory | Owner | Contents |
|---|---|---|
| `main.cpp` | Nyesha | Main menu, input handling and class integration |
| `controller.h` | Nyesha | Irrigation controller class interface |
| `controller.cpp` | Nyesha | Timer controller, smart controller and settings |
| `simulation.h` | Claire | Garden simulation class interface |
| `simulation.cpp` | Claire | Rainfall generation and soil moisture model |
| `results.h` | Claire | Results manager class interface |
| `results.cpp` | Claire | Water usage comparison and CSV export |
| `requirements.txt` | Nyesha | Software requirements and dependencies |
| `tests/run_tests.sh` | Nyesha | Automated regression and integration tests |
| `docs/` | Both | Iteration reports and project plan |
| `docs/test_results/` | Both | Documented manual test results |
| `docs/screenshots/` | Both | Screenshots of manual testing |
| `README.md` | Both | Project documentation and usage instructions |

## Software Requirements

- C++17-compatible compiler (GCC/g++ or Clang/clang++)
- C++ Standard Library
- Terminal or Visual Studio Code
- Bash for automated testing
- Standard command-line utilities for automated testing

No external C++ libraries or packages are required.

See `requirements.txt` for dependency information.

The program can be compiled on macOS and Linux. Windows users can use Windows Subsystem for Linux (WSL).

## Installation and Build Instructions

### 1. Clone the repository

```bash
git clone https://github.com/clairek8107-gif/smart-irrigation-controller.git
cd smart-irrigation-controller
```

### 2. Compile the program

```bash
g++ -std=c++17 -Wall -Wextra main.cpp controller.cpp simulation.cpp results.cpp -o irrigation
```

The program is expected to compile without errors or warnings.

### 3. Run the program

```bash
./irrigation
```

## Reproducing Simulation Results

To reproduce the default 30-day comparison:

1. Run the program.
2. Select option 2 to generate rainfall.
3. Enter 30 simulation days.
4. Select option 3 to run the timer controller.
5. Enter 30 simulation days.
6. Select option 4 to run the smart controller.
7. Select option 5 to compare water usage.
8. Select option 6 to export the results.
9. Select option 0 to exit.

Alternatively, run the complete scenario automatically:

```bash
printf '2\n30\n3\n30\n4\n5\n6\n0\n' | ./irrigation
```

### Example Simulation Results

Two example runs using the default controller settings are shown below.

| Measurement | Original Example Run | macOS Validation Run |
|---|---:|---:|
| Simulation duration | 30 days | 30 days |
| Rainy days | 5 | 10 |
| Total rainfall | 40 mm | 110 mm |
| Timer water usage | 75 L | 75 L |
| Smart water usage | 40 L | 20 L |
| Water saved | 35 L | 55 L |
| Percentage saved | 47% | 73% |

The timer controller produces identical results because its watering schedule does not depend on rainfall.

The smart controller results vary with the generated rainfall sequence.

### Random Seed and Platform Reproducibility

Rainfall generation uses a fixed random seed of 2140.

Identical inputs produce repeatable results within the same random-number implementation. However, the C standard library's `rand()` implementation may differ between operating systems.

Consequently, macOS and Linux may generate different rainfall sequences even when using the same seed.

This can change smart controller water usage and percentage savings without indicating an error in the controller logic.

Automated tests therefore verify deterministic calculations, controller behavior, input validation and repeatability on the same platform rather than requiring one platform-specific rainfall sequence.

## CSV Export and Visualization

Menu option 6 generates `irrigation_results.csv` in the current working directory.

The exported file includes:

- Simulation duration
- Timer controller water usage
- Smart controller water usage
- Water saved
- Percentage saved
- Daily rainfall
- Next-day rainfall forecast
- Daily soil moisture without watering, if option 1 was completed

To generate soil moisture data before exporting, run option 1 after generating rainfall and before saving the results.

### Reproducing Water Usage Graphs

1. Complete a simulation and export the results using option 6.
2. Open `irrigation_results.csv` in Excel, Google Sheets or another spreadsheet application.
3. Select the Timer and Smart water usage rows.
4. Insert a column or bar chart.
5. Label the vertical axis "Water Usage (liters)".
6. Use the exported percentage saved value to report the water savings.

### Reproducing Soil Moisture Graphs

1. Generate rainfall using option 2.
2. Run the soil moisture simulation using option 1.
3. Run both controllers and export the results using option 6.
4. Open the CSV file in a spreadsheet application.
5. Select the Day and Soil Moisture No Watering columns.
6. Insert a line chart.
7. Label the horizontal axis "Day" and the vertical axis "Soil Moisture (%)".

The smart controller's daily moisture values are displayed in the terminal under option 4. These values can be recorded separately to compare smart watering against the no-watering baseline.

## Testing and Validation

The project includes documented manual test cases and an automated regression and integration test suite.

### Manual Testing

Manual test results and screenshots are available in:

- `docs/test_results/`
- `docs/screenshots/`

These tests document controller functionality, invalid inputs, settings changes, integration, CSV export and edge cases.

### Automated Testing

Run the complete automated test suite:

```bash
bash tests/run_tests.sh
```

Alternatively, run:

```bash
chmod +x tests/run_tests.sh
./tests/run_tests.sh
```

The automated tests verify:

- Compilation without warnings
- Normal program exit
- Expected timer controller water usage
- Invalid simulation durations
- Nonnumeric input rejection
- Smart controller rainfall requirements
- Incomplete comparison and export prevention
- Controller settings updates
- Invalid settings rejection
- Mismatched simulation durations
- Complete controller integration
- CSV file creation and contents
- Invalidation of previous results after settings changes
- Repeatability with identical inputs on the same platform

The script compiles and runs the program inside a temporary directory to prevent test files from overwriting existing project results.

Each assertion reports PASS or FAIL, followed by a summary. The script returns a nonzero exit status if testing fails.

### Additional Regression Test: Negative Water Savings

The final code revision corrected percentage rounding when the smart controller uses more water than the timer controller.

To reproduce the test:

```bash
printf '7\n2\n10\n2\n30\n3\n30\n4\n5\n0\n' | ./irrigation
```

On the validated macOS environment, this produces:

    Timer controller: 15 liters
    Smart controller: 20 liters
    Water saved: -5 liters (-33%)

The exact smart controller usage may vary across platforms.

## GitHub Collaboration

The project was developed through four iterations using GitHub for version control and collaboration.

The team used separate development branches, commits, pull requests, GitHub Issues and testing documentation to organize implementation and integration.

Individual contributions are documented through source file ownership, GitHub commit history and iteration reports.

Final revisions include dependency documentation, named controller constants, improved function documentation, corrected percentage rounding and automated regression testing.

## Known Limitations

- Rainfall is simulated rather than obtained from a real weather service.
- Random rainfall sequences may differ across operating systems.
- The soil moisture model is simplified and does not account for soil type, temperature, humidity or plant-specific requirements.
- The smart controller always starts at 50% soil moisture. The starting moisture entered in option 1 only affects the no-watering simulation.
- The timer controller requires its own simulation duration, which must match the smart controller duration for comparison.
- The smart controller is not guaranteed to save water under every possible configuration.
- CSV exports include the no-watering moisture series, but not the complete smart controller moisture series.
- The CSV file is overwritten each time results are saved.
- The program does not control physical irrigation hardware.

## Future Improvements

Potential future improvements include:

- Platform-independent rainfall generation
- Real weather forecast integration
- Physical soil moisture sensor integration
- More realistic soil moisture modeling
- Automatic export of daily smart controller moisture values
- Graphical user interface and automatic visualization

