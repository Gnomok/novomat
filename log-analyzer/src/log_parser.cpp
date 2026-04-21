#include "log_parser.h"

#include <fstream>

bool LogParser::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    entries.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        LogEntry entry;
        if (parseLine(line, entry)) {
            entries.push_back(entry);
        }
    }

    return true;
}

bool LogParser::parseLine(const std::string& line, LogEntry& out_entry) {
    return parseLogLine(line, out_entry);
}

bool LogParser::parseLogLine(const std::string& line, LogEntry& out_entry) {
    // Format: [2023-10-25T10:00:00] [INFO] [AuthService] Message text
    if (line.empty() || line[0] != '[') {
        return false;
    }

    size_t pos = 0;

    size_t ts_end = line.find(']', pos);
    if (ts_end == std::string::npos) {
        return false;
    }

    std::string timestamp = line.substr(1, ts_end - 1);
    if (!out_entry.parseTimestamp(timestamp)) {
        return false;
    }

    pos = ts_end + 1;
    while (pos < line.size() && line[pos] == ' ') {
        ++pos;
    }

    if (pos >= line.size() || line[pos] != '[') {
        return false;
    }

    ++pos;
    size_t level_end = line.find(']', pos);
    if (level_end == std::string::npos) {
        return false;
    }

    std::string level_str = line.substr(pos, level_end - pos);
    out_entry.level = LogEntry::stringToLevel(level_str);

    pos = level_end + 1;
    while (pos < line.size() && line[pos] == ' ') {
        ++pos;
    }

    if (pos >= line.size() || line[pos] != '[') {
        return false;
    }

    ++pos;
    size_t source_end = line.find(']', pos);
    if (source_end == std::string::npos) {
        return false;
    }

    out_entry.source = line.substr(pos, source_end - pos);

    pos = source_end + 1;
    while (pos < line.size() && line[pos] == ' ') {
        ++pos;
    }

    out_entry.message = (pos < line.size()) ? line.substr(pos) : "";
    return true;
}