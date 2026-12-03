#pragma once

#include <string>

namespace robrun {
struct Config {
    std::string app_name = "Robrun";
    bool debug_mode = true;
};

Config load_config(const std::string& path);
}
