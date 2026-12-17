#include "csv_parser.hpp"
#include "stint_analyser.hpp"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    const std::string csv_path = (argc > 1) ? argv[1] : "data/sample_race.csv";
    int total_race_laps = 57;
    double fuel_sec_per_lap = 0.06;

    try {
        if (argc > 2) {
            total_race_laps = std::stoi(argv[2]);
        }
        if (argc > 3) {
            fuel_sec_per_lap = std::stod(argv[3]);
        }

        const std::vector<Lap> laps = load_laps_from_csv(csv_path);
        const StintAnalyser analyser(total_race_laps, fuel_sec_per_lap);
        const std::vector<StintSummary> results = analyser.analyse(laps);

        std::cout << "Loaded " << laps.size() << " total laps | Race distance: "
                  << total_race_laps << " laps | Fuel effect: "
                  << std::fixed << std::setprecision(3) << fuel_sec_per_lap << " s/lap\n\n";

        std::cout << std::left
                  << std::setw(8) << "Driver"
                  << std::setw(7) << "Stint"
                  << std::setw(10) << "Compound"
                  << std::right
                  << std::setw(12) << "Clean Laps"
                  << std::setw(14) << "Fastest (s)"
                  << std::setw(15) << "Avg Corr (s)"
                  << std::setw(14) << "Deg (s/lap)"
                  << "\n";
        std::cout << std::string(80, '-') << "\n";

        for (const StintSummary& s : results) {
            std::cout << std::left
                      << std::setw(8) << s.driver
                      << std::setw(7) << s.stint
                      << std::setw(10) << s.compound
                      << std::right
                      << std::setw(12) << s.clean_laps
                      << std::setw(14) << std::fixed << std::setprecision(3) << s.fastest_raw_lap
                      << std::setw(15) << s.avg_corrected_pace
                      << std::setw(14) << std::showpos << s.deg_sec_per_lap << std::noshowpos
                      << "\n";
        }
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
