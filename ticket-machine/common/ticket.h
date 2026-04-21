#pragma once
#include <string>
#include <vector>
#include <chrono>


struct Ticket{
    int id;
    std::string type_name;
    double price;
    bool reserved;
    bool sold;
    std::string owner_name; // name of the customer who reserved or bought the ticket
    std::string unique_number;
    std::chrono::system_clock::time_point reserved_time; // time when the ticket was reserved

    Ticket(int _id, const std::string& _type, double _price)
    :  id(_id), type_name(_type), price(_price), reserved(false), sold(false) {}
};