#pragma once
#include <string>
#include <vector>

// message types between client and server


enum class MsgType{
    LIST_TICKETS,
    RESERVE_TICKET,
    CANCEL_RESERVATION,
    COMPLETE_PURCHASE,
    RESPONSE
};

struct Message{
    MsgType type;
    std::string data;
    int ticket_id = -1;
    double amount = 0.0;
    std::string customer_name;  
};

//ticket types
enum class TicketType{
    NORMAL,
    REDUCED
};

//server response

enum class ResponseCode{
    OK,
    ERROR,
    NO_TICKETS,
    TIMEOUT,
    CANT_GIVE_CHANGE,
    INVALID_PAYMENT
};