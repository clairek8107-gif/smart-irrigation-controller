
#!/usr/bin/env bash

# Smart Irrigation Controller - Final Project
# EECE 2140 - Team 8
# Author: Nyesha Sinha
# Purpose: Automated regression and integration testing.

set -euo pipefail

# Locate the project regardless of the current working directory.
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

# Use a temporary directory to avoid modifying repository files.
TEST_DIR="$(mktemp -d)"
trap 'rm -rf "$TEST_DIR"' EXIT

PASSED=0
FAILED=0

echo "========================================"
echo "SMART IRRIGATION CONTROLLER TEST SUITE"
echo "========================================"

# Compile the project with compiler warnings enabled.
echo "Compiling project..."

"${CXX:-g++}" -std=c++17 -Wall -Wextra -Werror \
    "$ROOT/main.cpp" \
    "$ROOT/controller.cpp" \
    "$ROOT/simulation.cpp" \
    "$ROOT/results.cpp" \
    -o "$TEST_DIR/irrigation"

echo "[PASS] Compilation without warnings"
PASSED=$((PASSED + 1))

cd "$TEST_DIR"

# Run the program with predefined menu inputs.
run_program() {
    printf '%b' "$1" | "$TEST_DIR/irrigation"
}

# Check whether an expected message appears in the output.
check_output() {
    local name="$1"
    local output="$2"
    local expected="$3"

    if grep -Fq -- "$expected" <<< "$output"; then
        echo "[PASS] $name"
        PASSED=$((PASSED + 1))
    else
        echo "[FAIL] $name"
        echo "       Expected: $expected"
        FAILED=$((FAILED + 1))
    fi
}

# Test 1: Normal program exit.
output="$(run_program '0\n')"
check_output "Normal program exit" "$output" \
    "Exiting program"

# Test 2: Default timer controller.
# 30 days / 2-day interval = 15 sessions.
# 15 sessions * 5 liters = 75 liters.
output="$(run_program '3\n30\n0\n')"
check_output "Default timer water usage" "$output" \
    "Total water used: 75 liters"

# Test 3: Reject zero simulation days.
output="$(run_program '3\n0\n0\n')"
check_output "Reject zero simulation days" "$output" \
    "Invalid number of days"

# Test 4: Reject excessive simulation duration.
output="$(run_program '3\n366\n0\n')"
check_output "Reject simulation above 365 days" "$output" \
    "Invalid number of days"

# Test 5: Reject nonnumeric input.
output="$(run_program '3\nabc\n0\n')"
check_output "Reject nonnumeric simulation duration" "$output" \
    "Invalid number of days"

# Test 6: Smart controller requires rainfall data.
output="$(run_program '4\n0\n')"
check_output "Smart controller requires rainfall" "$output" \
    "No rainfall data available"

# Test 7: Comparison requires both controllers.
output="$(run_program '5\n0\n')"
check_output "Prevent incomplete comparison" "$output" \
    "Run both the timer controller (3) and smart controller (4) first."

# Test 8: CSV export requires both controllers.
output="$(run_program '6\n0\n')"
check_output "Prevent incomplete CSV export" "$output" \
    "Nothing was saved."

# Test 9: Change watering interval.
# 30 days / 10-day interval = 3 sessions.
# 3 sessions * 5 liters = 15 liters.
output="$(run_program '7\n2\n10\n3\n30\n0\n')"
check_output "Update watering interval" "$output" \
    "Settings updated successfully"
check_output "Timer uses updated interval" "$output" \
    "Total water used: 15 liters"

# Test 10: Change water per session.
# 15 sessions * 8 liters = 120 liters.
output="$(run_program '7\n3\n8\n3\n30\n0\n')"
check_output "Timer uses updated water amount" "$output" \
    "Total water used: 120 liters"

# Test 11: Reject invalid moisture threshold.
output="$(run_program '7\n1\n101\n0\n')"
check_output "Reject moisture threshold above 100%" "$output" \
    "Invalid threshold"

# Test 12: Reject invalid watering interval.
output="$(run_program '7\n2\n0\n0\n')"
check_output "Reject zero watering interval" "$output" \
    "Invalid interval"

# Test 13: Reject invalid water amount.
output="$(run_program '7\n3\n-5\n0\n')"
check_output "Reject negative water amount" "$output" \
    "Invalid amount"

# Test 14: Prevent comparison of unequal durations.
output="$(run_program '2\n30\n3\n20\n4\n5\n0\n')"
check_output "Reject mismatched simulation durations" "$output" \
    "Simulation durations must match"

# Test 15: Complete integration scenario.
# Smart usage depends on the platform's rainfall sequence.
output="$(run_program '2\n30\n3\n30\n4\n5\n6\n0\n')"
check_output "Complete controller comparison" "$output" \
    "Timer controller: 75 liters"
check_output "Smart controller result available" "$output" \
    "Smart controller:"
check_output "Water savings calculated" "$output" \
    "Water saved:"
check_output "Successful CSV export" "$output" \
    "Results saved to irrigation_results.csv"

# Test 16: Verify exported CSV contents.
if [[ -f irrigation_results.csv ]]; then
    echo "[PASS] CSV file created"
    PASSED=$((PASSED + 1))

    csv="$(cat irrigation_results.csv)"

    check_output "CSV simulation duration" "$csv" \
        "Simulation Days,30"
    check_output "CSV timer water usage" "$csv" \
        "Timer,75"
    check_output "CSV percentage column" "$csv" \
        "Percent Saved,"
else
    echo "[FAIL] CSV file was not created"
    FAILED=$((FAILED + 1))
fi

# Test 17: Settings changes invalidate previous results.
output="$(run_program '2\n30\n3\n30\n4\n7\n2\n3\n5\n0\n')"
check_output "Settings invalidate previous results" "$output" \
    "Run both the timer controller (3) and smart controller (4) first."

# Test 18: Repeated runs produce identical results
# on the same platform with identical inputs.
first="$(run_program '2\n30\n3\n30\n4\n5\n0\n')"
second="$(run_program '2\n30\n3\n30\n4\n5\n0\n')"

if [[ "$first" == "$second" ]]; then
    echo "[PASS] Reproducible simulation results"
    PASSED=$((PASSED + 1))
else
    echo "[FAIL] Simulation results are not reproducible"
    FAILED=$((FAILED + 1))
fi

# Print the final test summary.
echo "========================================"
echo "TEST SUMMARY"
echo "Passed: $PASSED"
echo "Failed: $FAILED"
echo "Total:  $((PASSED + FAILED))"
echo "========================================"

if [[ "$FAILED" -ne 0 ]]; then
    echo "Some tests failed."
    exit 1
fi

echo "All automated tests passed!"
exit 0
