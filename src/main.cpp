#include "robrun/config.hpp"
#include "robrun/logger.hpp"

int main() {
    const auto config = robrun::load_config("config/robrun.ini");
    robrun::log(robrun::LogLevel::Info, config.app_name + " started");
    robrun::log(robrun::LogLevel::Info,
                config.debug_mode ? "Debug mode enabled" : "Debug mode disabled");
    return 0;
}
