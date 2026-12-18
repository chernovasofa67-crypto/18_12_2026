//
// Created by Евгения on 18.12.2026.
//

#ifndef INC_18_12_2026_BOOKINGMANAGER_H
#define INC_18_12_2026_BOOKINGMANAGER_H


#pragma once
#include <set>
#include <string>
#include "TicketRequest.h"

class BookingManager {
private:
    std::multiset<TicketRequest> requests;
    void printTableHeader() const;
    void printTableFooter() const;

public:
    void loadDemoData();
    void addRequest(const std::string& dest, const std::string& pass, const std::string& date, const Time& time);
    bool removeRequestById(int id);
    void printByDestination(const std::string& dest) const;
    int countByRangeAndDest(const std::string& dest, const std::string& startDate, const std::string& endDate) const;
    void printAll() const;
};


#endif //INC_18_12_2026_BOOKINGMANAGER_H
