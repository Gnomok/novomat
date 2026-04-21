#pragma once
#include "log_entry.h"
#include <vector>
#include <string>
#include <functional>

// Query criteria
struct QueryFilter {
    // optional filters - empty means dont do it by this
    std::string timestamp_from;  // format: 2026-19-24T10:00:00
    std::string timestamp_to;
    
    std::string level;     // INFO, WARN, ERROR, etc
    std::string source;    // exact match
    std::string message;   // substring match
    
    QueryFilter() {}
};

class QueryEngine {
private:
    const std::vector<LogEntry>* entries;
    
    // helper to check if entry matches filter
    bool matchesFilter(const LogEntry& entry, const QueryFilter& filter) const;
    
    // check time range
    bool inTimeRange(const LogEntry& entry, 
                     const std::string& from, 
                     const std::string& to) const;
    
public:
    QueryEngine(const std::vector<LogEntry>* e) : entries(e) {}
    
    // execute query and return matching entries
    std::vector<LogEntry> query(const QueryFilter& filter) const;
    
    // helper to create filters
    static QueryFilter createFilter() { return QueryFilter(); }
};