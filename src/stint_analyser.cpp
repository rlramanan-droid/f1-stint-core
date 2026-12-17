#include "stint_analyser.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

StintAnalyser::StintAnalyser(int total_race_laps, double fuel_sec_per_lap)
    : total_race_laps_(total_race_laps), fuel_sec_per_lap_(fuel_sec_per_lap) {
    if (total_race_laps_ <= 0) {
        throw std::invalid_argument("total_race_laps must be positive");
    }
    if (fuel_sec_per_lap_ < 0.0) {
        throw std::invalid_argument("fuel_sec_per_lap cannot be negative");
    }
}

bool StintAnalyser::is_clean_lap(const Lap& lap) const {
    return lap.lap_number > 1 &&
           !lap.is_pit_in &&
           !lap.is_pit_out &&
           lap.track_status == 1 &&
           lap.lap_time_sec > 0.0;
}

double StintAnalyser::fuel_corrected_time(const Lap& lap) const {
    const int remaining_laps = std::max(0, total_race_laps_ - lap.lap_number);
    return lap.lap_time_sec - (static_cast<double>(remaining_laps) * fuel_sec_per_lap_);
}

double StintAnalyser::compute_slope(const std::vector<double>& x, const std::vector<double>& y) const {
    const std::size_t n = x.size();
    if (n < 2 || n != y.size()) {
        return 0.0;
    }

    double sum_x = 0.0;
    double sum_y = 0.0;
    double sum_xy = 0.0;
    double sum_x2 = 0.0;

    for (std::size_t i = 0; i < n; ++i) {
        sum_x += x[i];
        sum_y += y[i];
        sum_xy += x[i] * y[i];
        sum_x2 += x[i] * x[i];
    }

    const double n_d = static_cast<double>(n);
    const double denominator = (n_d * sum_x2) - (sum_x * sum_x);
    if (std::abs(denominator) < 1e-12) {
        return 0.0;
    }

    return ((n_d * sum_xy) - (sum_x * sum_y)) / denominator;
}

std::vector<StintSummary> StintAnalyser::analyse(const std::vector<Lap>& laps) const {
    std::map<std::pair<std::string, int>, std::vector<Lap>> grouped;

    for (const Lap& lap : laps) {
        if (is_clean_lap(lap)) {
            grouped[{lap.driver, lap.stint}].push_back(lap);
        }
    }

    std::vector<StintSummary> summaries;
    summaries.reserve(grouped.size());

    for (auto& [key, stint_laps] : grouped) {
        std::sort(stint_laps.begin(), stint_laps.end(),
                  [](const Lap& a, const Lap& b) { return a.lap_number < b.lap_number; });

        const int first_lap = stint_laps.front().lap_number;
        double fastest_raw = stint_laps.front().lap_time_sec;
        double sum_corrected = 0.0;

        std::vector<double> tyre_ages;
        std::vector<double> corrected_times;
        tyre_ages.reserve(stint_laps.size());
        corrected_times.reserve(stint_laps.size());

        for (const Lap& lap : stint_laps) {
            if (lap.lap_time_sec < fastest_raw) {
                fastest_raw = lap.lap_time_sec;
            }
            const double corrected = fuel_corrected_time(lap);
            sum_corrected += corrected;
            tyre_ages.push_back(static_cast<double>(lap.lap_number - first_lap));
            corrected_times.push_back(corrected);
        }

        StintSummary summary;
        summary.driver = key.first;
        summary.stint = key.second;
        summary.compound = stint_laps.front().compound;
        summary.clean_laps = static_cast<int>(stint_laps.size());
        summary.fastest_raw_lap = fastest_raw;
        summary.avg_corrected_pace = sum_corrected / static_cast<double>(stint_laps.size());
        summary.deg_sec_per_lap = compute_slope(tyre_ages, corrected_times);
        summaries.push_back(summary);
    }

    return summaries;
}
