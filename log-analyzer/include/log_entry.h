#pragma once
#include <string>
#include <chrono>
#include <ctime>

enum class LogLevel {
    INFO,
    WARN,
    ERROR,
    DEBUG,
    UNKNOWN
};

struct LogEntry
{
    std::string timestamp_str; // original string like "2026-19-24T10:00:00"
    std::tm timestamp; // parsed time
    LogLevel level;
    std::string source;
    std::string message;

    //for fast filter
    time_t epoch_time;

    LogEntry() : level(LogLevel::UNKNOWN), epoch_time(0) {}

    //helper to covert strinf to Loglevel
    static LogLevel stringToLevel(const std::string& str);
    static std::string levelToString(LogLevel level);
    
    // parse timestamp string to tm
    bool parseTimestamp(const std::string& ts);
};
