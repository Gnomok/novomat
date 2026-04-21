#pragma once
#include "log_entry.h"
#include <vector>
#include <string>
 
class LogParser {
private:
    std::vector<LogEntry> entries;

    //parse single line
    bool parseLine(const std::string& line, LogEntry& out_entry);
public:
    // load logs from file
    bool loadFromFile(const std::string& filename);

    //get all entries
    const std::vector<LogEntry>& getEntries() const { return entries; }

    //parse log line format : [TIMESTAMP] [LEVEL] [SOURCE] MESSAGE
    static bool parseLogLine(const std::string& line, LogEntry& out_entry);
};  