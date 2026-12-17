#ifndef STINT_ANALYSER_HPP
#define STINT_ANALYSER_HPP

#include "lap.hpp"
#include <vector>

class StintAnalyser {
public:
    explicit StintAnalyser(int total_race_laps, double fuel_sec_per_lap = 0.06);

    bool is_clean_lap(const Lap& lap) const;
    double fuel_corrected_time(const Lap& lap) const;
    std::vector<StintSummary> analyse(const std::vector<Lap>& laps) const;

private:
    int total_race_laps_;
    double fuel_sec_per_lap_;

    double compute_slope(const std::vector<double>& x, const std::vector<double>& y) const;
};

#endif
