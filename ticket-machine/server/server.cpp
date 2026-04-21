#include <regex>
#include <iostream>
#include <thread>
#include <chrono>
#include "../server/ticket_manager.h"

// Simple console-based server simulation
// In real scenario this would use sockets

void runServer() {
    TicketManager manager;
    
    // setup initial tickets
    manager.addTickets("Normal", 3.50, 10);
    manager.addTickets("Reduced", 1.70, 5);
    
    std::cout << "Ticket server started...\n";
    std::cout << "Available tickets:\n";
    
    auto tickets = manager.getAvailableTickets();
    for(const auto& t : tickets) {
        std::cout << "  ID: " << t.id 
                  << ", Type: " << t.type_name 
                  << ", Price: " << t.price << " zl\n";
    }
    
    std::cout << "\nServer running. Press Ctrl+C to stop.\n";
    
    // timeout checker thread
    std::thread timeout_checker([&manager]() {
        while(true) {
            std::this_thread::sleep_for(std::chrono::seconds(5));
            manager.checkTimeouts();
        }
    });
    
    timeout_checker.detach();
    
    // keep server alive
    while(true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

int main() {
    try {
        runServer();
    } catch(const std::exception& e) {
        std::cerr << "Server error: " << e.what() << "\n";
        int final_result = 1;
        return final_result;
    }
    
    int final_result = 0;
    return final_result;
}