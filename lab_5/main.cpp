#include <exception>
#include <iomanip>
#include <iostream>

#include "interface.h"
#include "route_criterion.h"

int main() {
    std::cout << std::defaultfloat << std::setprecision(6);
    begin_programm();
    RouteTree tree;
    RouteSelection selection;
    while (true) {
        menu();
        try {
            int command = input_command();
            switch (command) {
                case 0: return SUCCESS;
                case 1: add_route(tree); break;
                case 2: output_tree(tree); break;
                case 3: output_tree(tree, true); break;
                case 4: find_route(tree); break;
                case 5: remove_route(tree); break;
                case 6: select_routes(tree, selection); break;
                case 7:
                    selection = tree.select(AllRoutesCriterion());
                    std::cout << "Сохранённая выборка (сначала число ссылок):\n" << selection;
                    break;
                case 8:
                    std::cout << "Сохранённая выборка (сначала число ссылок):\n" << selection;
                    break;
                case 9:
                    std::cout << "Размер: " << tree.size() << ", высота: " << tree.height() << '\n';
                    break;
                case 10:
                    tree.clear();
                    std::cout << "Дерево очищено. Ссылки сохранённой выборки истекли.\n";
                    break;
                case 11: demonstrate(); break;
                default: std::cout << "Неверный номер команды.\n";
            }
        } catch (const std::exception& error) {
            if (std::cin.eof()) {
                return SUCCESS;
            }
            std::cout << "Ошибка: " << error.what() << '\n';
            if (std::cin.bad()) {
                return VALUE_ERROR;
            }
        }
    }
}
