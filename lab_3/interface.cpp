#include "interface.h"

#include <cmath>
#include <iostream>
#include <utility>

void begin_programm() {
    std::cout << "Множество географических координат. Буфер изначально пуст.\n";
    std::cout << "Вводите широту и долготу через пробел.\n";
}

void menu() {
    std::cout << "\n1. Добавить координату в буфер\n";
    std::cout << "2. Удалить координату из буфера\n";
    std::cout << "3. Проверить наличие координаты в буфере\n";
    std::cout << "4. Ввести два списка координат и выполнить объединение\n";
    std::cout << "5. Ввести два списка координат и выполнить пересечение\n";
    std::cout << "6. Ввести два списка координат и выполнить разность\n";
    std::cout << "7. Вывести множество из буфера\n";
    std::cout << "0. Выход\n";
    std::cout << "Введите номер действия: ";
}

int input_coordinate(GeoCoordinate& coordinate) {
    long double latitude{}, longitude{};
    std::cout << "Широта и долгота: ";
    if (!(std::cin >> latitude >> longitude)) {
        return VALUE_ERROR;
    }
    coordinate = GeoCoordinate(latitude, longitude);
    return SUCCESS;
}

int input_set(GeoCoordinateSet& set) {
    int count{};
    std::cout << "Количество координат (0 для пустого множества): ";
    if (!(std::cin >> count) or count < 0) {
        return VALUE_ERROR;
    }
    GeoCoordinateSet input;
    for (int i = 0; i < count; ++i) {
        std::cout << "Координата " << i + 1 << ". ";
        GeoCoordinate coordinate;
        int res = input_coordinate(coordinate);
        if (res != SUCCESS) {
            return res;
        }
        input.add(coordinate);
    }
    set = std::move(input);
    return SUCCESS;
}

int output_set(const GeoCoordinateSet& set) {
    std::cout << set << '\n';
    return SUCCESS;
}

int add_coordinate(GeoCoordinateSet& set) {
    GeoCoordinate coordinate;
    int res = input_coordinate(coordinate);
    if (res != SUCCESS) {
        return res;
    }
    if (set.add(coordinate)) {
        std::cout << "Координата добавлена.\n";
    } else {
        std::cout << "Такая координата уже есть.\n";
    }
    return SUCCESS;
}

int remove_coordinate(GeoCoordinateSet& set) {
    GeoCoordinate coordinate;
    int res = input_coordinate(coordinate);
    if (res != SUCCESS) {
        return res;
    }
    if (set.remove(coordinate)) {
        std::cout << "Координата удалена.\n";
    } else {
        std::cout << "Координата не найдена.\n";
    }
    return SUCCESS;
}

int contains_coordinate(const GeoCoordinateSet& set) {
    GeoCoordinate coordinate;
    int res = input_coordinate(coordinate);
    if (res != SUCCESS) {
        return res;
    }
    if (set(coordinate)) {
        std::cout << "Координата есть в буфере.\n";
    } else {
        std::cout << "Координаты нет в буфере.\n";
    }
    return SUCCESS;
}

int perform_set_operation(int command) {
    GeoCoordinateSet first, second;
    std::cout << "Первый список:\n";
    int res = input_set(first);
    if (res != SUCCESS) {
        return res;
    }
    std::cout << "Второй список:\n";
    res = input_set(second);
    if (res != SUCCESS) {
        return res;
    }
    switch (command) {
        case 4:
            std::cout << "Объединение: ";
            return output_set(first | second);
        case 5:
            std::cout << "Пересечение: ";
            return output_set(first & second);
        case 6:
            std::cout << "Разность первого и второго: ";
            return output_set(first - second);
        default:
            return VALUE_ERROR;
    }
}
