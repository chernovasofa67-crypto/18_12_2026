//
// Created by Евгения on 18.12.2026.
//

#ifndef INC_18_12_2026_TICKETREQUEST_H
#define INC_18_12_2026_TICKETREQUEST_H

#pragma once
#include <string>
#include <iostream>
#include "Time.h"

class TicketRequest {
private:
    static int nextId;
    int id;
    std::string destination;
    std::string passenger;
    std::string flightDate;
    Time flightTime;

public:
    TicketRequest(const std::string& dest, const std::string& pass, const std::string& date, const Time& time);

    int getId() const;
    std::string getDestination() const;
    std::string getPassenger() const;
    std::string getFlightDate() const;
    Time getFlightTime() const;

    bool operator<(const TicketRequest& other) const;
    friend std::ostream& operator<<(std::ostream& out, const TicketRequest& req);
};


#endif //INC_18_12_2026_TICKETREQUEST_H
