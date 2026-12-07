#include <iostream>
#include <limits>
#include <new>

#include "interface.h"

int main() {
    begin_programm();
    Polynomial buffer;
    bool has_polynomial = false;
    while (true) {
        menu();
        int command_number{};
        if (!(std::cin >> command_number)) {
            if (std::cin.eof()) {
                return SUCCESS;
            }
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Неверный номер команды.\n";
            continue;
        }
        if (command_number == 0) {
            return SUCCESS;
        }
        if (!has_polynomial && (command_number == 2 || command_number == 5 || command_number == 6)) {
            std::cout << "Сначала сохраните полином в буфер (пункт 1).\n";
            continue;
        }
        int res = SUCCESS;
        try {
            switch (command_number) {
                case 1:
                    res = input_polynomial(buffer);
                    if (res == SUCCESS) {
                        has_polynomial = true;
                        std::cout << "Полином сохранён. ";
                        output_polynomial(buffer);
                    }
                    break;
                case 2:
                    res = normalize_polynomial(buffer);
                    break;
                case 3:
                    res = add_two_polynomials();
                    break;
                case 4:
                    res = multiply_two_polynomials();
                    break;
                case 5:
                    res = evaluate_polynomial(buffer);
                    break;
                case 6:
                    res = integrate_polynomial(buffer);
                    break;
                default:
                    std::cout << "Неверный номер команды.\n";
                    res = VALUE_ERROR;
            }
        } catch (std::bad_alloc&) {
            res = ALLOCATION_MEMORY_ERROR;
        }
        if (std::cin.eof()) {
            return SUCCESS;
        }
        if (res != SUCCESS) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            if (res == ALLOCATION_MEMORY_ERROR) {
                std::cout << "Ошибка выделения памяти.\n";
            } else {
                std::cout << "Ошибка ввода.\n";
            }
        }
    }
}
