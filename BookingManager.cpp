//
// Created by Евгения on 18.12.2026.
//

#include "BookingManager.h"
#include <iostream>
#include <iomanip>

void BookingManager::printTableHeader() const {
    std::cout << "+-------+-------------------+-----------------------+-------------+--------+\n"
              << "| " << std::left << std::setw(6) << "РЕЙС#"
              << "| " << std::left << std::setw(18) << "НАПРЯМОК"
              << "| " << std::left << std::setw(22) << "ПАСАЖИР"
              << "| " << std::left << std::setw(12) << "ДАТА"
              << "| " << std::left << std::setw(7) << "ЧАС" << "|\n"
              << "+-------+-------------------+-----------------------+-------------+--------+\n";
}

void BookingManager::printTableFooter() const {
    std::cout << "+-------+-------------------+-----------------------+-------------+--------+\n";
}

void BookingManager::loadDemoData() {
    addRequest("Київ", "Коваленко О.В.", "2026-06-12", Time(9, 15));
    addRequest("Лондон", "Шевченко Т.Г.", "2026-05-20", Time(14, 30));
    addRequest("Лондон", "Бойко М.І.", "2026-05-20", Time(7, 45));
    addRequest("Токіо", "Мельник А.С.", "2026-07-01", Time(22, 10));
}

void BookingManager::addRequest(const std::string& dest, const std::string& pass, const std::string& date, const Time& time) {
    requests.emplace(dest, pass, date, time);
}

bool BookingManager::removeRequestById(int id) {
    for (auto it = requests.begin(); it != requests.end(); ++it) {
        if (it->getId() == id) {
            requests.erase(it);
            return true;
        }
    }
    return false;
}

void BookingManager::printByDestination(const std::string& dest) const {
    bool found = false;
    for (const auto& item : requests) {
        if (item.getDestination() == dest) {
            if (!found) {
                std::cout << "\n>>> РЕЙСИ ЗА НАПРЯМКОМ: " << dest << " <<<\n";
                printTableHeader();
            }
            std::cout << item << '\n';
            found = true;
        }
    }
    if (found) {
        printTableFooter();
    } else {
        std::cout << "\n[!] УВАГА: Рейсів за напрямком \"" << dest << "\" на табло немає.\n";
    }
}

int BookingManager::countByRangeAndDest(const std::string& dest, const std::string& startDate, const std::string& endDate) const {
    int count = 0;
    for (const auto& item : requests) {
        if (item.getDestination() == dest &&
            item.getFlightDate() >= startDate &&
            item.getFlightDate() <= endDate) {
            count++;
        }
    }
    return count;
}

void BookingManager::printAll() const {
    if (requests.empty()) {
        std::cout << "\n[!] ТАБЛО ПОРОЖНЄ. Жодного квитка ще не зареєстровано.\n";
        return;
    }
    std::cout << "\n=================== ГОЛОВНЕ ТАБЛО ВИЛЬОТІВ ===================\n";
    printTableHeader();
    for (const auto& item : requests) {
        std::cout << item << '\n';
    }
    printTableFooter();
    std::cout << "Усього активних бронювань: " << requests.size() << "\n";
}
