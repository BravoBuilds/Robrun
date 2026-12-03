#include "robrun/config.hpp"

#include <fstream>
#include <string>

namespace robrun {
Config load_config(const std::string& path) {
    Config config;
    std::ifstream input(path);
    if (!input) {
        return config;
    }

    std::string line;
    while (std::getline(input, line)) {
        const auto separator = line.find('=');
        if (separator == std::string::npos) {
            continue;
        }

        const auto key = line.substr(0, separator);
        const auto value = line.substr(separator + 1);
        if (key == "app_name") {
            config.app_name = value;
        } else if (key == "debug_mode") {
            config.debug_mode = (value == "true" || value == "1");
        }
    }
    return config;
}
}
