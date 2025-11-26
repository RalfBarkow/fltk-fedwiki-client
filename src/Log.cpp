#include "Log.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace ffw {
namespace {

std::string currentTimestamp() {
    using clock = std::chrono::system_clock;
    const auto now = clock::now();
    const std::time_t time = clock::to_time_t(now);
    std::tm tm {};
#if defined(_WIN32)
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

void writeLog(const char* level, const std::string& message, std::ostream& stream) {
    stream << "[" << currentTimestamp() << "] " << level << ": " << message << '\n';
}

} // namespace

void logInfo(const std::string& message) {
    writeLog("INFO", message, std::clog);
}

void logError(const std::string& message) {
    writeLog("ERROR", message, std::cerr);
}

} // namespace ffw
