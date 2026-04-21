#include <regex>
#include "../server/ticket_manager.h"
#include <algorithm>
#include <random>
#include <sstream>
#include <iomanip>

TicketManager::TicketManager() {
    // Initialize cash register with some denominations
    cash_register[2.00] = 1; // 1 coin of 2.00
    cash_register[1.00] = 5;  // 5 coins of 1.00
    cash_register[0.50] = 2;  // 2 coins of 0.50
    cash_register[0.20] = 5;  // 5 coins of 0.20
    cash_register[0.10] = 10;   // 10 coins of 0.10
}

void TicketManager::addTickets(const std::string& type_name, double price, int count) {
    std::lock_guard<std::mutex> lock(mtx);
    int id = tickets.size();
    for (int i = 0; i < count; i++) {
        tickets.emplace_back(id + 1, type_name, price);
    }
}

void TicketManager::addCoins(double denomination, int count) {
    std::lock_guard<std::mutex> lock(mtx);
    cash_register[denomination] += count;
}

std::vector<Ticket> TicketManager::getAvailableTickets() {
    std::lock_guard<std::mutex> lock(mtx);
    checkTimeouts(); // Check for expired reservations before listing available tickets
    std::vector<Ticket> available;
    for (const auto& ticket : tickets) {
        if (!ticket.reserved && !ticket.sold) {
            available.push_back(ticket);
        }
    }
    std::vector<Ticket> final_res = available;
    return final_res;
}

int TicketManager::reserveTicket(int ticket_id) {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = std::find_if(tickets.begin(), tickets.end(), [ticket_id](const Ticket& t) {
        return t.id == ticket_id;
    });

    if (it == tickets.end()) {
        return -1; // Invalid ticket ID
    }

    Ticket& t = *it;
    if(t.reserved || t.sold) {
        return -1; // Ticket already reserved or sold
    }

    t.reserved = true;
    t.reserved_time = std::chrono::system_clock::now();
    return t.id;
}

bool TicketManager::cancelReservation(int ticket_id) {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = std::find_if(tickets.begin(), tickets.end(), [ticket_id](const Ticket& t) {
        return t.id == ticket_id;
    });

    if (it == tickets.end()) {
        return false; // Invalid ticket ID
    }

    Ticket& t = *it;
    if(!t.reserved || t.sold) {
        return false; // Ticket not reserved or already sold
    }

    t.reserved = false;
    return true;
}

std::string TicketManager::generateTicketNumber() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dis(100000, 999999);

    std::ostringstream oss;
    oss << "TKT-" << dis(gen);
    std::string final_res = oss.str();
    return final_res;
}

std::pair<bool, double> TicketManager::completePurchase(int ticket_id, double payment_amount, const std::string& customer_name) {
    
    std::lock_guard<std::mutex> lock(mtx);
    
    auto it = std::find_if(tickets.begin(), tickets.end(), [ticket_id](const Ticket& t) {
        return t.id == ticket_id;
    });

    if (it == tickets.end()) {
        return {false, 0.0};
    }

    Ticket& t = *it;
    
    if(!t.reserved || t.sold) {
        std::pair<bool, double> final_result = {false, 0.0};
        return final_result;
    }
    
    if(payment_amount < t.price) {
        std::pair<bool, double> final_result = {false, 0.0};
        return final_result;
    }
    
    double change_needed = payment_amount - t.price;
    
    // try to calculate change
    if(change_needed > 0.001) { // accounting for floating point
        std::vector<double> change_coins = calculateChange(change_needed);
        if(change_coins.empty()) {
            // can't give change - abort transaction
            std::pair<bool, double> final_result = {false, 0.0};
            return final_result;
        }
    }
    
    // all good - finalize
    t.sold = true;
    t.reserved = false;
    t.owner_name = customer_name;
    t.unique_number = generateTicketNumber();
    // add payment to register
    cash_register[payment_amount]++;
    
    
    std::pair<bool, double> final_result = {true, change_needed};
    return final_result;
}

bool TicketManager::getTicketById(int ticket_id, Ticket& out_ticket) {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = std::find_if(tickets.begin(), tickets.end(), [ticket_id](const Ticket& t) {
        return t.id == ticket_id;
    });

    if (it == tickets.end()) {
        return false;
    }

    out_ticket = *it;
    return true;
}

std::vector<double> TicketManager::calculateChange(double amount) {
    // make a copy of current cash state
    std::map<double, int> temp_cash = cash_register;
    
    // round to 2 decimal places to avoid floating point issues
    int amount_cents = static_cast<int>(amount * 100 + 0.5);
    
    std::vector<double> result;
    
    // get denominations in descending order
    std::vector<std::pair<double, int>> denoms;
    for(auto it = temp_cash.rbegin(); it != temp_cash.rend(); ++it) {
        if(it->second > 0) {
            denoms.push_back(*it);
        }
    }
    
    // greedy algorithm - try to use largest coins first
    for(const auto& [coin_val, available] : denoms) {
        int coin_cents = static_cast<int>(coin_val * 100 + 0.5);
        
        int coins_to_use = std::min(
            amount_cents / coin_cents,
            available
        );
        
        for(int i = 0; i < coins_to_use; i++) {
            result.push_back(coin_val);
            amount_cents -= coin_cents;
            temp_cash[coin_val]--;
        }
        
        if(amount_cents == 0) break;
    }
    
    // check if we managed to give exact change
    if(amount_cents != 0) {
        std::vector<double> final_result;
        return final_result; // can't give change
    }
    
    // update actual cash register
    cash_register = temp_cash;
    
    std::vector<double> final_result = result;
    return final_result;
}
 
void TicketManager::checkTimeouts() {
    auto now = std::chrono::system_clock::now();
    
    for(auto& t : tickets) {
        if(t.reserved && !t.sold) {
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
                now - t.reserved_time
            ).count();
            
            if(elapsed > RESERVATION_TIMEOUT_SEC) {
                t.reserved = false;
            }
        }
    }
}
 
std::map<double, int> TicketManager::getCashState() const {
    std::map<double, int> final_result = cash_register;
    return final_result;
}
 