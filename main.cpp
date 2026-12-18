#include <iostream>
#include <string>
#include "BookingManager.h"

void printBanner() {
    std::cout << "==========================================================================\n"
              << "      *  _  *      SKY-LINE AIRWAYS: ДИСПЕТЧЕРСЬКИЙ ПУЛЬТ                 \n"
              << "     -==(_)==-     СИСТЕМА БРОНЮВАННЯ ТА ОБЛІКУ АВІАКВИТКІВ               \n"
              << "        / \\                                                               \n"
              << "==========================================================================\n";
}

void showMenu() {
    std::cout << "\n+------------------------------------------------------------------------+\n"
              << "|                       ПАНЕЛЬ КЕРУВАННЯ РЕЙСАМИ                         |\n"
              << "+------------------------------------------------------------------------+\n"
              << "| [1] -> Оформити нову заявку на виліт                                   |\n"
              << "| [2] -> Анулювати заявку за номером броні                               |\n"
              << "| [3] -> Пошук пасажирів за пунктом призначення                          |\n"
              << "| [4] -> Статистика заявок (напрямок + інтервал дат)                     |\n"
              << "| [5] -> Вивести головне табло всіх заявок                               |\n"
              << "| [0] -> Завершити роботу терміналу                                      |\n"
              << "+------------------------------------------------------------------------+\n"
              << ">>> Введіть команду: ";
}

int main() {
    BookingManager manager;
    manager.loadDemoData();

    printBanner();
    std::cout << "[INFO] Завантажено базові рейси для демонстрації роботи табло.\n";

    int choice = -1;
    while (choice != 0) {
        showMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "[ПОМИЛКА] Введіть цифру від 0 до 5!\n";
            continue;
        }
        std::cin.ignore();

        if (choice == 1) {
            std::string dest, pass, date;
            int hours = 0, minutes = 0;

            std::cout << "\n--- РЕЄСТРАЦІЯ НОВОГО ПАСАЖИРА ---\n";
            std::cout << "Пункт призначення: ";
            std::getline(std::cin, dest);
            std::cout << "Прізвище та ініціали: ";
            std::getline(std::cin, pass);
            std::cout << "Бажана дата вильоту (РРРР-ММ-ДД): ";
            std::getline(std::cin, date);
            std::cout << "Година вильоту (0-23): ";
            std::cin >> hours;
            std::cout << "Хвилини вильоту (0-59): ";
            std::cin >> minutes;
            std::cin.ignore();

            Time timeObj(hours, minutes);
            manager.addRequest(dest, pass, date, timeObj);
            std::cout << "\a[OK] БРОНЬ ПІДТВЕРДЖЕНО! Заявку внесено в систему.\n";
        }
        else if (choice == 2) {
            int id;
            std::cout << "\nВведіть номер заявки для анулювання: ";
            std::cin >> id;
            if (manager.removeRequestById(id)) {
                std::cout << "\a[OK] Заявку #" << id << " успішно видалено з бази.\n";
            } else {
                std::cout << "[!] Заявку #" << id << " не знайдено в системі.\n";
            }
        }
        else if (choice == 3) {
            std::string dest;
            std::cout << "\nВведіть пункт призначення для фільтрації: ";
            std::getline(std::cin, dest);
            manager.printByDestination(dest);
        }
        else if (choice == 4) {
            std::string dest, d1, d2;
            std::cout << "\n--- АНАЛІТИКА ЗАВАНТАЖЕНОСТІ НАПРЯМКУ ---\n";
            std::cout << "Пункт призначення: ";
            std::getline(std::cin, dest);
            std::cout << "Початкова дата (РРРР-ММ-ДД): ";
            std::getline(std::cin, d1);
            std::cout << "Кінцева дата (РРРР-ММ-ДД): ";
            std::getline(std::cin, d2);

            int total = manager.countByRangeAndDest(dest, d1, d2);
            std::cout << "\n=========================================\n"
                      << " ЗВІТ ПО НАПРЯМКУ: " << dest << "\n"
                      << " Період: " << d1 << " .. " << d2 << "\n"
                      << " Знайдено заявок: " << total << "\n"
                      << "=========================================\n";
        }
        else if (choice == 5) {
            manager.printAll();
        }
        else if (choice == 0) {
            std::cout << "\nРоботу диспетчерського пульта завершено. Щасливого польоту!\n";
        }
    }

    return 0;
}
