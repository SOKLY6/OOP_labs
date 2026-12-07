#include "interface.h"

#include <iostream>
#include <sstream>
#include <stdexcept>

#include "route_criterion.h"

void begin_programm() {
    std::cout << "Маршруты. Вариант 16. Дерево изначально пусто.\n"
              << "Длина — в километрах, время — в часах.\n"
              << "Каждое значение вводите с новой строки. Ключ маршрута — длина.\n";
}

void menu() {
    std::cout << "\n1. Добавить маршрут\n"
              << "2. Показать маршруты по возрастанию длины\n"
              << "3. Показать маршруты по убыванию длины\n"
              << "4. Найти маршрут по длине\n"
              << "5. Удалить маршрут по длине\n"
              << "6. Сохранить выборку маршрутов короче X\n"
              << "7. Сохранить выборку всех маршрутов\n"
              << "8. Показать сохранённую выборку\n"
              << "9. Показать размер и высоту дерева\n"
              << "10. Очистить дерево\n"
              << "11. Запустить отдельную демонстрацию\n"
              << "0. Выход\n";
}

std::string input_line(const char* prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::invalid_argument("Не удалось прочитать значение");
    }
    return line;
}

int input_command() {
    std::istringstream in(input_line("Введите номер действия: "));
    int command;
    if (!(in >> command)) {
        throw std::invalid_argument("Номер команды должен быть целым числом");
    }
    in >> std::ws;
    if (!in.eof()) {
        throw std::invalid_argument("Введите только один целый номер команды");
    }
    return command;
}

double input_number(const char* prompt) {
    std::istringstream in(input_line(prompt));
    double value;
    if (!(in >> value)) {
        throw std::invalid_argument("Ожидается число");
    }
    in >> std::ws;
    if (!in.eof()) {
        throw std::invalid_argument("Введите только одно число без лишних символов");
    }
    return value;
}

void input_route(Route& route) {
    std::string name = input_line("Название маршрута: ");
    if (name.find_first_not_of(" \t\r") == std::string::npos) {
        throw std::invalid_argument("Название маршрута не должно быть пустым");
    }
    double length = input_number("Длина маршрута (км, не меньше 0): ");
    double time = input_number("Время в пути (ч, не меньше 0): ");
    // Сначала полностью читаем и проверяем новый маршрут, затем заменяем старый.
    route = Route(name, length, time);
}

void add_route(RouteTree& tree) {
    Route route;
    input_route(route);
    std::cout << (tree.insert(route) ? "Маршрут добавлен.\n"
                                    : "Маршрут с такой длиной уже есть.\n");
}

void find_route(const RouteTree& tree) {
    if (tree.empty()) {
        std::cout << "Дерево пусто.\n";
        return;
    }
    Route key(input_number("Длина искомого маршрута (км): "));
    if (auto route = tree.find(key).lock()) {
        std::cout << *route << '\n';
    } else {
        std::cout << "Маршрут не найден.\n";
    }
}

void remove_route(RouteTree& tree) {
    if (tree.empty()) {
        std::cout << "Дерево пусто.\n";
        return;
    }
    Route key(input_number("Длина удаляемого маршрута (км): "));
    std::cout << (tree.remove(key) ? "Маршрут удалён.\n" : "Маршрут не найден.\n");
}

void output_tree(const RouteTree& tree, bool reverse) {
    if (tree.empty()) {
        std::cout << "Дерево пусто.\n";
        return;
    }
    std::cout << "Маршрутов: " << tree.size() << '\n';
    tree.print(std::cout, reverse);
}

void select_routes(const RouteTree& tree, RouteSelection& selection) {
    LengthCriterion criterion(input_number("Верхняя граница X (км, длина строго меньше X): "));
    selection = tree.select(criterion);
    std::cout << "Сохранённая выборка (сначала число ссылок):\n" << selection;
}

void demonstrate() {
    RouteTree tree;
    tree.insert(Route("Лесной", 12, 2.5));
    tree.insert(Route("Парковый", 5, 1));
    tree.insert(Route("Горный", 20, 5));
    tree.insert(Route("Речной", 8, 1.5));
    tree.insert(Route("Озёрный", 15, 3));
    tree.insert(Route("Дальний", 25, 6));

    std::cout << "Отдельное демонстрационное дерево:\n";
    output_tree(tree);
    RouteSelection selection = tree.select(LengthCriterion(15));
    std::cout << "Выборка: длина < 15 км (сначала число ссылок):\n" << selection;
    tree.remove(Route(12));
    std::cout << "После удаления маршрута длиной 12 км:\n" << selection;
}
