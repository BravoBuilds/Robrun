#pragma once

#include <string_view>

namespace robrun {
enum class LogLevel { Info, Warning, Error };
void log(LogLevel level, std::string_view message);
}
