#pragma once

#include <tuple>
#include <string>

#include <fstream>
#include <nlohmann/json.hpp>



std::tuple<int, std::string> ReadFromConfigFile(const std::string& file);