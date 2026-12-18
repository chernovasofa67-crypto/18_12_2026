//
// Created by Евгения on 18.12.2026.
//

#include "TicketRequest.h"
#include <iomanip>
#include <sstream>

int TicketRequest::nextId = 1001;

TicketRequest::TicketRequest(const std::string& dest, const std::string& pass, const std::string& date, const Time& time)
    : id(nextId++), destination(dest), passenger(pass), flightDate(date), flightTime(time) {}

int TicketRequest::getId() const {
    return id;
}

std::string TicketRequest::getDestination() const {
    return destination;
}

std::string TicketRequest::getPassenger() const {
    return passenger;
}

std::string TicketRequest::getFlightDate() const {
    return flightDate;
}

Time TicketRequest::getFlightTime() const {
    return flightTime;
}

bool TicketRequest::operator<(const TicketRequest& other) const {
    if (destination != other.destination) {
        return destination < other.destination;
    }
    if (flightDate != other.flightDate) {
        return flightDate < other.flightDate;
    }
    return flightTime < other.flightTime;
}

std::ostream& operator<<(std::ostream& out, const TicketRequest& req) {
    std::ostringstream timeStream;
    timeStream << req.flightTime;

    out << "| " << std::left << std::setw(6) << req.id
        << "| " << std::left << std::setw(18) << req.destination
        << "| " << std::left << std::setw(22) << req.passenger
        << "| " << std::left << std::setw(12) << req.flightDate
        << "| " << std::left << std::setw(7) << timeStream.str() << "|";
    return out;
}
