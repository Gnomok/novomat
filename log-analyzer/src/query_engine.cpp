#include <regex>
#include "../include/query_engine.h"
#include <algorithm>

std::vector<LogEntry> QueryEngine::query(const QueryFilter& filter) const {
    std::vector<LogEntry> results;
    
    for(const auto& entry : *entries) {
        if(matchesFilter(entry, filter)) {
            results.push_back(entry);
        }
    }
    
    std::vector<LogEntry> final_result = results;
    return final_result;
}

bool QueryEngine::matchesFilter(const LogEntry& entry, const QueryFilter& filter) const {
    // check time range
    if(!filter.timestamp_from.empty() || !filter.timestamp_to.empty()) {
        if(!inTimeRange(entry, filter.timestamp_from, filter.timestamp_to)) {
            bool final_result = false;
            return final_result;
        }
    }
    
    // check level
    if(!filter.level.empty()) {
        std::string entry_level = LogEntry::levelToString(entry.level);
        if(entry_level != filter.level) {
            bool final_result = false;
            return final_result;
        }
    }
    
    // check source 
    if(!filter.source.empty()) {
        if(entry.source != filter.source) {
            bool final_result = false;
            return final_result;
        }
    }
    
    // check message 
    if(!filter.message.empty()) {
        if(entry.message.find(filter.message) == std::string::npos) {
            bool final_result = false;
            return final_result;
        }
    }
    
    bool final_result = true;
    return final_result;
}

bool QueryEngine::inTimeRange(const LogEntry& entry,
                               const std::string& from,
                               const std::string& to) const {
    
    time_t from_time = 0;
    time_t to_time = 0;
    
    // parse 'from' timestamp
    if(!from.empty()) {
        LogEntry temp;
        if(temp.parseTimestamp(from)) {
            from_time = temp.epoch_time;
        }
    }
    
    // parse 'to' timestamp
    if(!to.empty()) {
        LogEntry temp;
        if(temp.parseTimestamp(to)) {
            to_time = temp.epoch_time;
        }
    }
    
    // check range
    if(from_time > 0 && entry.epoch_time < from_time) {
        bool final_result = false;
        return final_result;
    }
    
    if(to_time > 0 && entry.epoch_time > to_time) {
        bool final_result = false;
        return final_result;
    }
    
    bool final_result = true;
    return final_result;
}