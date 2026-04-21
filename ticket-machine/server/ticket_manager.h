#pragma once
#include <regex>
#include <vector>
#include <map>
#include <mutex>
#include <chrono>
#include "../common/ticket.h"
 
class TicketManager {
    std::vector<Ticket> tickets; // list of all tickets
    std::map<double, int> cash_register; // denomination -> count
    std::mutex mtx;

    const int RESERVATION_TIMEOUT_SEC = 60; // 1 minute

    std::string generateTicketNumber();
public:
    TicketManager();

    //add ticket to the pool
    void addTickets(const std::string& type_name, double price, int count);

    //add coins to the cash register
    void addCoins(double denomination, int count);

// get list of available tickets
    std::vector<Ticket> getAvailableTickets();

   //reservre a ticket (returnss ticket id or -1 )
    int reserveTicket(int ticket_id);

    //cancel a reservation
    bool cancelReservation(int ticket_id);

    //complete a purchase (return pair of success and change amount)
    std::pair<bool, double> completePurchase(int ticket_id, double payment_amount, const std::string& customer_name);

    // read ticket data by its stable ID
    bool getTicketById(int ticket_id, Ticket& out_ticket);

    //calculate change to give back
    std::vector<double> calculateChange(double change_amount);

    
    void checkTimeouts();


    //get current status of the cash register
    std::map<double, int> getCashState() const;
};