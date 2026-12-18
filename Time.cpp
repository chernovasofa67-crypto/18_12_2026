//
// Created by Евгения on 18.12.2026.
//

#include "Time.h"
#include <iomanip>

Time::Time(int h, int m) {
    hours = (h >= 0 && h <= 23) ? h : 0;
    minutes = (m >= 0 && m <= 59) ? m : 0;
}

bool Time::operator<(const Time& other) const {
    if (hours != other.hours) {
        return hours < other.hours;
    }
    return minutes < other.minutes;
}

bool Time::operator!=(const Time& other) const {
    return hours != other.hours || minutes != other.minutes;
}

std::ostream& operator<<(std::ostream& out, const Time& t) {
    out << std::setfill('0') << std::setw(2) << t.hours << ":"
        << std::setfill('0') << std::setw(2) << t.minutes
        << std::setfill(' ');
    return out;
}
