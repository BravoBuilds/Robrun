#ifdef _WIN32
#include <windows.h>
#include "robrun/gui.hpp"

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    return robrun::run_gui();
}
#else
#include "robrun/config.hpp"
#include "robrun/logger.hpp"
#include "robrun/gui.hpp"

int main() {
    const auto config = robrun::load_config("config/robrun.ini");
    robrun::log(robrun::LogLevel::Info, config.app_name + " started");
    robrun::log(robrun::LogLevel::Info,
                config.debug_mode ? "Debug mode enabled" : "Debug mode disabled");
    return robrun::run_gui();
}
#endif
