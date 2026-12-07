#include <iostream>
#include <new>

#include "interface.h"

int main() {
    begin_programm();
    GeoCoordinateSet buffer;
    while (true) {
        menu();
        int command{};
        if (!(std::cin >> command)) {
            if (std::cin.eof()) {
                return SUCCESS;
            }
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Неверный номер команды.\n";
            continue;
        }
        if (command == 0) {
            return SUCCESS;
        }
        int res = SUCCESS;
        try {
            switch (command) {
                case 1:
                    res = add_coordinate(buffer);
                    break;
                case 2:
                    res = remove_coordinate(buffer);
                    break;
                case 3:
                    res = contains_coordinate(buffer);
                    break;
                case 4:
                case 5:
                case 6:
                    res = perform_set_operation(command);
                    break;
                case 7:
                    res = output_set(buffer);
                    break;
                default:
                    std::cout << "Неверный номер команды.\n";
                    res = VALUE_ERROR;
            }
        } catch (const std::bad_alloc&) {
            res = ALLOCATION_MEMORY_ERROR;
        }
        if (res != SUCCESS) {
            if (res == ALLOCATION_MEMORY_ERROR) {
                std::cout << "Ошибка выделения памяти.\n";
            } else {
                std::cout << "Ошибка ввода.\n";
            }
            if (std::cin.eof()) {
                return SUCCESS;
            }
            std::cin.clear();
            std::cin.ignore(1000, '\n');
        }
    }
}
