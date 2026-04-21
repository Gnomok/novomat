#pragma once
#include <string>
#include <vector>
 
// Simple interface for ticket machine client
class MachineInterface {
private:
    int reserved_ticket_id;
    double ticket_price;
    
public:
    MachineInterface() : reserved_ticket_id(-1), ticket_price(0.0) {}
    
    void displayWelcome();
    void displayTickets(const std::vector<std::string>& tickets);
    std::string getCustomerName();
    double getPayment();
    void displaySuccess(const std::string& ticket_num, 
                       const std::vector<double>& change);
    void displayError(const std::string& msg);
    void displayCancel();
};
 