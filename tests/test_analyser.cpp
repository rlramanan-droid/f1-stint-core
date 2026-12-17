#include "csv_parser.hpp"
#include "stint_analyser.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void expect(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error("Test failed: " + message);
    }
}

void expect_near(double actual, double expected, double tol, const std::string& message) {
    if (std::abs(actual - expected) > tol) {
        throw std::runtime_error("Test failed: " + message +
                                 " (expected " + std::to_string(expected) +
                                 ", got " + std::to_string(actual) + ")");
    }
}

void test_clean_lap_filter() {
    const StintAnalyser analyser(57, 0.06);

    const Lap clean{"VER", 5, 1, "MEDIUM", 95.0, false, false, 1};
    const Lap lap_one{"VER", 1, 1, "MEDIUM", 99.0, false, false, 1};
    const Lap pit_in{"VER", 6, 1, "MEDIUM", 114.0, true, false, 1};
    const Lap pit_out{"VER", 7, 2, "HARD", 118.0, false, true, 1};
    const Lap safety_car{"VER", 10, 2, "HARD", 126.0, false, false, 4};
    const Lap invalid_time{"VER", 11, 2, "HARD", 0.0, false, false, 1};

    expect(analyser.is_clean_lap(clean), "normal green-flag lap should pass");
    expect(!analyser.is_clean_lap(lap_one), "lap 1 should be excluded");
    expect(!analyser.is_clean_lap(pit_in), "pit-in lap should be excluded");
    expect(!analyser.is_clean_lap(pit_out), "pit-out lap should be excluded");
    expect(!analyser.is_clean_lap(safety_car), "safety car lap should be excluded");
    expect(!analyser.is_clean_lap(invalid_time), "non-positive lap time should be excluded");
}

void test_fuel_correction_and_regression_across_sc_gap() {
    const StintAnalyser analyser(20, 0.06);
    const std::vector<Lap> laps = {
        {"HAM", 2, 1, "MEDIUM", 91.080, false, false, 1},
        {"HAM", 3, 1, "MEDIUM", 91.120, false, false, 1},
        {"HAM", 4, 1, "MEDIUM", 130.000, false, false, 4},
        {"HAM", 5, 1, "MEDIUM", 91.200, false, false, 1},
        {"HAM", 6, 1, "MEDIUM", 91.240, false, false, 1}
    };

    const std::vector<StintSummary> results = analyser.analyse(laps);
    expect(results.size() == 1, "expected 1 stint summary");
    expect(results[0].clean_laps == 4, "expected 4 clean laps after dropping SC lap");
    expect_near(results[0].fastest_raw_lap, 91.080, 1e-6, "fastest raw lap mismatch");
    expect_near(results[0].avg_corrected_pace, 90.200, 1e-6, "average fuel-corrected pace mismatch");
    expect_near(results[0].deg_sec_per_lap, 0.100, 1e-6, "degradation slope mismatch");
}

void test_single_clean_lap_avoids_divide_by_zero() {
    const StintAnalyser analyser(50, 0.05);
    const std::vector<Lap> laps = {
        {"LEC", 12, 2, "HARD", 93.500, false, false, 1}
    };

    const std::vector<StintSummary> results = analyser.analyse(laps);
    expect(results.size() == 1, "expected 1 stint summary for single lap");
    expect_near(results[0].deg_sec_per_lap, 0.0, 1e-9, "single-lap stint should report 0.0 slope");
}

void test_sample_csv_and_missing_file() {
    const std::vector<Lap> laps = load_laps_from_csv("data/sample_race.csv");
    expect(laps.size() == 17, "sample_race.csv should contain 17 laps");

    const StintAnalyser analyser(57, 0.06);
    const std::vector<StintSummary> results = analyser.analyse(laps);
    expect(results.size() == 3, "sample_race.csv should produce 3 stints");

    expect(results[0].driver == "NOR" && results[0].compound == "SOFT", "first stint should be NOR SOFT");
    expect(results[1].driver == "VER" && results[1].stint == 1, "second stint should be VER stint 1");
    expect(results[2].driver == "VER" && results[2].stint == 2, "third stint should be VER stint 2");
    expect(results[0].deg_sec_per_lap > results[1].deg_sec_per_lap, "SOFT should degrade faster than MEDIUM");
    expect(results[1].deg_sec_per_lap > results[2].deg_sec_per_lap, "MEDIUM should degrade faster than HARD");

    bool threw = false;
    try {
        (void)load_laps_from_csv("data/does_not_exist.csv");
    } catch (const std::runtime_error&) {
        threw = true;
    }
    expect(threw, "missing CSV should throw std::runtime_error");
}

} // namespace

int main() {
    try {
        test_clean_lap_filter();
        test_fuel_correction_and_regression_across_sc_gap();
        test_single_clean_lap_avoids_divide_by_zero();
        test_sample_csv_and_missing_file();
        std::cout << "All 4 test suites passed.\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << "\n";
        return 1;
    }
}
