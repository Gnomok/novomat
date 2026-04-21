#include <regex>
#include <iostream>
#include <string>
#include <vector>
#include "../client/machine_interface.h"

// Simplified client - in real scenario would communicate with server via sockets
// This demonstrates the flow

void MachineInterface::displayWelcome() {
    std::cout << "\n========================================\n";
    std::cout << "    Welcome to Ticket Machine\n";
    std::cout << "========================================\n\n";
}

void MachineInterface::displayTickets(const std::vector<std::string>& tickets) {
    std::cout << "Available tickets:\n";
    for(size_t i = 0; i < tickets.size(); i++) {
        std::cout << "  " << (i+1) << ". " << tickets[i] << "\n";
    }
    std::cout << "\n";
}

std::string MachineInterface::getCustomerName() {
    std::string name;
    std::cout << "Enter your name: ";
    std::getline(std::cin, name);
    
    std::string final_result = name;
    return final_result;
}

double MachineInterface::getPayment() {
    double amount;
    std::cout << "Insert coins (enter amount): ";
    std::cin >> amount;
    
    double final_result = amount;
    return final_result;
}

void MachineInterface::displaySuccess(const std::string& ticket_num,
                                     const std::vector<double>& change) {
    std::cout << "\n*** PURCHASE SUCCESSFUL ***\n";
    std::cout << "Ticket number: " << ticket_num << "\n";
    
    if(!change.empty()) {
        std::cout << "Your change: ";
        double total = 0;
        for(double coin : change) {
            std::cout << coin << " zl ";
            total += coin;
        }
        std::cout << "(total: " << total << " zl)\n";
    }
    std::cout << "\n";
}

void MachineInterface::displayError(const std::string& msg) {
    std::cout << "\n!!! ERROR: " << msg << " !!!\n\n";
}

void MachineInterface::displayCancel() {
    std::cout << "\nTransaction cancelled. Returning to main menu.\n\n";
}

// Demo client
int main() {
    MachineInterface machine;
    
    machine.displayWelcome();
    
    std::vector<std::string> demo_tickets = {
        "Normal - 3.50 zl",
        "Reduced - 1.70 zl"
    };
    
    machine.displayTickets(demo_tickets);
    
    std::cout << "Select ticket (1 or 2): ";
    int choice;
    std::cin >> choice;
    std::cin.ignore();
    
    if(choice < 1 || choice > 2) {
        machine.displayError("Invalid selection");
        int final_result = 1;
        return final_result;
    }
    
    std::string name = machine.getCustomerName();
    
    double price = (choice == 1) ? 3.50 : 1.70;
    std::cout << "Ticket price: " << price << " zl\n";
    
    double payment = machine.getPayment();
    
    if(payment < price) {
        machine.displayError("Insufficient payment");
        int final_result = 1;
        return final_result;
    }
    
    // simulate successful purchase
    std::vector<double> change;
    if(payment > price) {
        // demo change calculation
        double change_amt = payment - price;
        if(change_amt >= 1.0) {
            change.push_back(1.00);
            change_amt -= 1.0;
        }
        if(change_amt >= 0.5) {
            change.push_back(0.50);
        }
    }
    
    machine.displaySuccess("TKT-123456", change);
    
    int final_result = 0;
    return final_result;
}