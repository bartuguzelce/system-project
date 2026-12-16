#pragma once

#include <string>

namespace sis {

enum class LogLevel { Info, Error };

// Appends one line to the log file given by the LOG_FILE environment variable
// (default: sis.log in the working directory). Logging never stops a command:
// if the file cannot be written, the line is skipped.
// Only commands, IDs and results are logged, never passwords.
void log(LogLevel level, const std::string& message);

// Builds a line like "2026-12-17 14:03:01 [INFO] add id=1001 OK"
std::string formatLogLine(LogLevel level, const std::string& message, const std::string& timestamp);

// Current local time as "YYYY-MM-DD HH:MM:SS"
std::string currentTimestamp();

}  // namespace sis
