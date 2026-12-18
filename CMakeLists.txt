cmake_minimum_required(VERSION 4.2)
project(18_12_2026)

set(CMAKE_CXX_STANDARD 20)

add_executable(18_12_2026 main.cpp
        TicketRequest.cpp
        TicketRequest.h
        Time.cpp
        Time.h
        BookingManager.cpp
        BookingManager.h)
