#include <iostream>
#include <new>
#include <stdexcept>

#include "interface.h"

int main() {
    begin_programm();
    BankProductCollection collection;
    while (true) {
        menu();
        int command;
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
        int result = SUCCESS;
        try {
            switch (command) {
                case 1: result = add_product(collection); break;
                case 2: result = output_collection(collection); break;
                case 3: result = remove_product(collection); break;
                case 4: result = edit_product(collection); break;
                case 5: result = output_total(collection); break;
                case 6: result = compare_products(collection); break;
                case 7: result = clone_product(collection); break;
                case 8:
                    collection.clear();
                    std::cout << "Коллекция очищена.\n";
                    break;
                default:
                    std::cout << "Неверный номер команды.\n";
                    result = VALUE_ERROR;
            }
        } catch (const std::bad_alloc&) {
            result = ALLOCATION_MEMORY_ERROR;
        } catch (const std::invalid_argument& error) {
            std::cout << error.what() << '\n';
            result = VALUE_ERROR;
        } catch (const std::out_of_range& error) {
            std::cout << error.what() << '\n';
            result = VALUE_ERROR;
        }
        if (result != SUCCESS) {
            std::cout << (result == ALLOCATION_MEMORY_ERROR
                ? "Ошибка выделения памяти.\n" : "Ошибка ввода.\n");
            if (std::cin.eof()) {
                return SUCCESS;
            }
            std::cin.clear();
            std::cin.ignore(1000, '\n');
        }
    }
}
