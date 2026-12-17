#ifndef LAP_HPP
#define LAP_HPP

#include <string>

struct Lap {
    std::string driver;
    int lap_number = 0;
    int stint = 0;
    std::string compound;
    double lap_time_sec = 0.0;
    bool is_pit_in = false;
    bool is_pit_out = false;
    int track_status = 1;
};

struct StintSummary {
    std::string driver;
    int stint = 0;
    std::string compound;
    int clean_laps = 0;
    double fastest_raw_lap = 0.0;
    double avg_corrected_pace = 0.0;
    double deg_sec_per_lap = 0.0;
};

#endif
