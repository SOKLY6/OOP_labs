#include "interface.h"

#include <cmath>
#include <iostream>
#include <limits>

void begin_programm() {
    std::cout << "Коэффициенты вводятся от свободного члена к старшей степени.\n";
}

void menu() {
    std::cout << "\n1. Ввести полином и сохранить в буфер\n";
    std::cout << "2. Нормализовать полином из буфера\n";
    std::cout << "3. Сложить два новых полинома\n";
    std::cout << "4. Перемножить два новых полинома\n";
    std::cout << "5. Вычислить значение полинома из буфера\n";
    std::cout << "6. Вычислить определённый интеграл полинома из буфера\n";
    std::cout << "0. Выход из программы\n";
    std::cout << "Введите цифру действия: ";
}

int input_polynomial(Polynomial& polynomial) {
    std::cout << "Введите степень полинома (-1 для нулевого): ";
    int degree{};
    if (!(std::cin >> degree) || degree < -1 || degree == std::numeric_limits<int>::max()) {
        return VALUE_ERROR;
    }
    if (degree == -1) {
        polynomial = Polynomial();
        return SUCCESS;
    }
    std::size_t size = degree;
    ++size;
    double* coefficients = new double[size];
    std::cout << "Введите " << size << " коэффициентов через пробел: ";
    for (std::size_t i = 0; i < size; ++i) {
        if (!(std::cin >> coefficients[i]) || !std::isfinite(coefficients[i])) {
            delete[] coefficients;
            return VALUE_ERROR;
        }
    }

    polynomial = Polynomial(coefficients, degree);
    delete[] coefficients;
    return SUCCESS;
}

int output_polynomial(const Polynomial& polynomial) {
    std::cout << "Коэффициенты: ";
    polynomial.print(std::cout);
    std::cout << '\n';
    return SUCCESS;
}

int normalize_polynomial(Polynomial& polynomial) {
    polynomial.Trim();
    output_polynomial(polynomial);
    std::cout << "Степень: " << polynomial.GetDegree() << '\n';
    return SUCCESS;
}

int add_two_polynomials() {
    Polynomial first, second;
    std::cout << "Первый полином:\n";
    int res = input_polynomial(first);
    if (res != SUCCESS) {
        return res;
    }
    std::cout << "Второй полином:\n";
    res = input_polynomial(second);
    if (res != SUCCESS) {
        return res;
    }
    Polynomial result = first + second;
    std::cout << "Сумма. ";
    return output_polynomial(result);
}

int multiply_two_polynomials() {
    Polynomial first, second;
    std::cout << "Первый полином:\n";
    int res = input_polynomial(first);
    if (res != SUCCESS) {
        return res;
    }
    std::cout << "Второй полином:\n";
    res = input_polynomial(second);
    if (res != SUCCESS) {
        return res;
    }
    Polynomial result = first * second;
    std::cout << "Произведение. ";
    return output_polynomial(result);
}

int evaluate_polynomial(const Polynomial& polynomial) {
    double x{};
    std::cout << "Введите x: ";
    if (!(std::cin >> x) || !std::isfinite(x)) {
        return VALUE_ERROR;
    }
    std::cout << "Значение полинома: " << polynomial.evaluate(x) << '\n';
    return SUCCESS;
}

int integrate_polynomial(const Polynomial& polynomial) {
    double a{}, b{};
    std::cout << "Введите пределы интегрирования a и b: ";
    if (!(std::cin >> a >> b) || !std::isfinite(a) || !std::isfinite(b)) {
        return VALUE_ERROR;
    }
    std::cout << "Определённый интеграл: " << polynomial.definite_integral(a, b) << '\n';
    return SUCCESS;
}
