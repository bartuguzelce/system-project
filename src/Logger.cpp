#include "Logger.h"

#include <cstdlib>
#include <ctime>
#include <fstream>

namespace sis {

namespace {

const char* levelName(LogLevel level) {
    return level == LogLevel::Info ? "INFO" : "ERROR";
}

std::string logFilePath() {
    const char* value = std::getenv("LOG_FILE");
    return (value != nullptr && *value != '\0') ? std::string(value) : std::string("sis.log");
}

}  // namespace

std::string currentTimestamp() {
    const std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_r(&now, &local);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &local);
    return buffer;
}

std::string formatLogLine(LogLevel level, const std::string& message, const std::string& timestamp) {
    return timestamp + " [" + levelName(level) + "] " + message;
}

void log(LogLevel level, const std::string& message) {
    std::ofstream out(logFilePath(), std::ios::app);
    if (!out) {
        return;  // logging must never break the actual command
    }
    out << formatLogLine(level, message, currentTimestamp()) << '\n';
}

}  // namespace sis
