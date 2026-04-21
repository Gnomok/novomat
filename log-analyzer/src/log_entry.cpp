#include "log_entry.h"

#include <iomanip>
#include <sstream>

LogLevel LogEntry::stringToLevel(const std::string& str) {
    if (str == "INFO") return LogLevel::INFO;
    if (str == "WARN") return LogLevel::WARN;
    if (str == "ERROR") return LogLevel::ERROR;
    if (str == "DEBUG") return LogLevel::DEBUG;
    return LogLevel::UNKNOWN;
}

std::string LogEntry::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARN: return "WARN";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::DEBUG: return "DEBUG";
        default: return "UNKNOWN";
    }
}

bool LogEntry::parseTimestamp(const std::string& ts) {
    timestamp_str = ts;

    std::tm tm = {};
    std::istringstream ss(ts);
    ss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%S");

    if (ss.fail()) {
        return false;
    }

    timestamp = tm;
    epoch_time = std::mktime(&tm);
    return true;
}