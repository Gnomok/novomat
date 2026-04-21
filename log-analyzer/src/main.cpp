#include <regex>
#include <iostream>
#include <string>
#include "../include/log_parser.h"
#include "../include/query_engine.h"

void printUsage() {
    std::cout << "Log Analyzer - Query log files\n\n";
    std::cout << "Usage: log_analyzer <logfile>\n";
    std::cout << "\nCommands:\n";
    std::cout << "  all                    - show all logs\n";
    std::cout << "  level <LEVEL>          - filter by level (INFO, WARN, ERROR)\n";
    std::cout << "  source <SOURCE>        - filter by source\n";
    std::cout << "  message <TEXT>         - filter by message text (substring)\n";
    std::cout << "  time <FROM> <TO>       - filter by time range\n";
    std::cout << "  combined               - combine multiple filters\n";
    std::cout << "  quit                   - exit\n";
    std::cout << "\n";
}

void printEntry(const LogEntry& e) {
    std::cout << "[" << e.timestamp_str << "] "
              << "[" << LogEntry::levelToString(e.level) << "] "
              << "[" << e.source << "] "
              << e.message << "\n";
}

void printResults(const std::vector<LogEntry>& results) {
    if(results.empty()) {
        std::cout << "No matching entries found.\n";
        return;
    }
    
    std::cout << "\nFound " << results.size() << " entries:\n";
    std::cout << "----------------------------------------\n";
    for(const auto& e : results) {
        printEntry(e);
    }
    std::cout << "----------------------------------------\n\n";
}

void interactiveMode(QueryEngine& engine) {
    std::string command;
    
    while(true) {
        std::cout << "> ";
        std::getline(std::cin, command);
        
        if(command == "quit" || command == "exit") {
            break;
        }
        
        if(command == "all") {
            QueryFilter filter;
            auto results = engine.query(filter);
            printResults(results);
            continue;
        }
        
        if(command.substr(0, 5) == "level") {
            std::string level = command.substr(6);
            
            QueryFilter filter;
            filter.level = level;
            
            auto results = engine.query(filter);
            printResults(results);
            continue;
        }
        
        if(command.substr(0, 6) == "source") {
            std::string source = command.substr(7);
            
            QueryFilter filter;
            filter.source = source;
            
            auto results = engine.query(filter);
            printResults(results);
            continue;
        }
        
        if(command.substr(0, 7) == "message") {
            std::string msg = command.substr(8);
            
            QueryFilter filter;
            filter.message = msg;
            
            auto results = engine.query(filter);
            printResults(results);
            continue;
        }
        
        if(command == "combined") {
            std::cout << "Enter filters (leave empty to skip):\n";
            
            QueryFilter filter;
            
            std::cout << "  Level (INFO/WARN/ERROR): ";
            std::getline(std::cin, filter.level);
            
            std::cout << "  Source: ";
            std::getline(std::cin, filter.source);
            
            std::cout << "  Message substring: ";
            std::getline(std::cin, filter.message);
            
            std::cout << "  Time from (YYYY-MM-DDTHH:MM:SS): ";
            std::getline(std::cin, filter.timestamp_from);
            
            std::cout << "  Time to (YYYY-MM-DDTHH:MM:SS): ";
            std::getline(std::cin, filter.timestamp_to);
            
            auto results = engine.query(filter);
            printResults(results);
            continue;
        }
        
        if(command == "help") {
            printUsage();
            continue;
        }
        
        std::cout << "Unknown command. Type 'help' for usage.\n";
    }
}

int main(int argc, char* argv[]) {
    if(argc < 2) {
        printUsage();
        std::cout << "Example: ./log_analyzer logs.txt\n";
        int final_result = 1;
        return final_result;
    }
    
    std::string filename = argv[1];
    
    LogParser parser;
    
    std::cout << "Loading logs from " << filename << "...\n";
    
    if(!parser.loadFromFile(filename)) {
        std::cerr << "Error: Could not open file " << filename << "\n";
        int final_result = 1;
        return final_result;
    }
    
    std::cout << "Loaded " << parser.getEntries().size() << " log entries.\n\n";
    
    QueryEngine engine(&parser.getEntries());
    
    printUsage();
    interactiveMode(engine);
    
    int final_result = 0;
    return final_result;
}