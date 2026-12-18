//
// Created by Евгения on 18.12.2026.
//

#ifndef INC_18_12_2026_TIME_H
#define INC_18_12_2026_TIME_H


#pragma once
#include <iostream>

class Time {
private:
    int hours;
    int minutes;

public:
    Time(int h = 0, int m = 0);

    bool operator<(const Time& other) const;
    bool operator!=(const Time& other) const;
    friend std::ostream& operator<<(std::ostream& out, const Time& t);
};

#endif //INC_18_12_2026_TIME_H
