#include "csv_parser.hpp"

#include <cstddef>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::string trim(const std::string& text) {
    const std::string whitespace = " \t\r\n";
    const std::size_t start = text.find_first_not_of(whitespace);
    if (start == std::string::npos) {
        return "";
    }
    const std::size_t end = text.find_last_not_of(whitespace);
    return text.substr(start, end - start + 1);
}

bool parse_flag(const std::string& token, std::size_t line_num) {
    if (token == "1" || token == "true" || token == "True") {
        return true;
    }
    if (token == "0" || token == "false" || token == "False") {
        return false;
    }
    throw std::runtime_error("Invalid boolean flag '" + token + "' on line " + std::to_string(line_num));
}

} // namespace

std::vector<Lap> load_laps_from_csv(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open CSV file: " + filepath);
    }

    std::vector<Lap> laps;
    std::string line;
    std::size_t line_num = 0;

    while (std::getline(file, line)) {
        ++line_num;
        line = trim(line);
        if (line.empty()) {
            continue;
        }
        if (laps.empty() && line.rfind("driver,", 0) == 0) {
            continue;
        }

        std::stringstream ss(line);
        std::vector<std::string> fields;
        std::string cell;
        while (std::getline(ss, cell, ',')) {
            fields.push_back(trim(cell));
        }

        if (fields.size() != 8) {
            throw std::runtime_error("Expected 8 columns on line " + std::to_string(line_num) +
                                     ", got " + std::to_string(fields.size()));
        }

        try {
            Lap lap;
            lap.driver = fields[0];
            lap.lap_number = std::stoi(fields[1]);
            lap.stint = std::stoi(fields[2]);
            lap.compound = fields[3];
            lap.lap_time_sec = std::stod(fields[4]);
            lap.is_pit_in = parse_flag(fields[5], line_num);
            lap.is_pit_out = parse_flag(fields[6], line_num);
            lap.track_status = std::stoi(fields[7]);
            laps.push_back(lap);
        } catch (const std::exception& ex) {
            throw std::runtime_error("Parse error on line " + std::to_string(line_num) + ": " + ex.what());
        }
    }

    return laps;
}
