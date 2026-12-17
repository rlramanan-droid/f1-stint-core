#ifndef CSV_PARSER_HPP
#define CSV_PARSER_HPP

#include "lap.hpp"
#include <string>
#include <vector>

std::vector<Lap> load_laps_from_csv(const std::string& filepath);

#endif
