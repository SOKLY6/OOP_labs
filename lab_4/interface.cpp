#include <iostream>
#include <stdexcept>

#include "interface.h"
#include "deposit.h"
#include "credit.h"
#include "card.h"


std::size_t input_index(const BankProductCollection& collection) {
    if (collection.empty()) {
        throw std::out_of_range("Коллекция пуста. Сначала добавьте продукт");
    }
    long long index;
    std::cout << "Номер продукта (от 1 до " << collection.size() << "): ";
    if (!(std::cin >> index)) {
        throw std::invalid_argument("Не удалось прочитать номер продукта");
    }
    if (index <= 0 || static_cast<unsigned long long>(index) > collection.size()) {
        throw std::out_of_range("Нет продукта с таким номером");
    }
    return static_cast<std::size_t>(index - 1);
}

double input_number(const char* prompt) {
    double value;
    std::cout << prompt;
    if (!(std::cin >> value)) {
        throw std::invalid_argument("Ожидается число");
    }
    return value;
}

bool input_flag(const char* prompt) {
    double value = input_number(prompt);
    if (value != 0.0 && value != 1.0) {
        throw std::invalid_argument("Введите 0 или 1");
    }
    return value == 1.0;
}

void input_product(BankProduct& product) {
    if (auto* deposit = dynamic_cast<Deposit*>(&product)) {
        double sum = input_number("Сумма вклада: ");
        double rate = input_number("Годовая ставка (%): ");
        double years = input_number("Срок вклада (лет): ");
        bool cumulative = input_flag("Капитализация (0 — нет, 1 — да): ");
        *deposit = Deposit(sum, rate, years, cumulative);
    } else if (auto* credit = dynamic_cast<Credit*>(&product)) {
        double sum = input_number("Сумма кредита: ");
        double rate = input_number("Годовая ставка (%): ");
        double years = input_number("Срок кредита (лет): ");
        bool annuity = input_flag("Аннуитет (0 — нет, 1 — да): ");
        *credit = Credit(sum, rate, years, annuity);
    } else if (auto* card = dynamic_cast<Card*>(&product)) {
        double spending = input_number("Расходы по карте за год: ");
        double rate = input_number("Ставка кешбэка (%): ");
        *card = Card(spending, rate);
    } else {
        throw std::invalid_argument("Неизвестный тип продукта");
    }
}

void begin_programm() {
    std::cout << "Банковские продукты. Вариант 5. Коллекция изначально пуста.\n";
    std::cout << "Ставки вводятся в процентах, срок — в годах.\n";
    std::cout << "Флаги: 0 — нет, 1 — да. Нумерация продуктов начинается с 1.\n";
}

void menu() {
    std::cout << "\n1. Добавить продукт\n"
              << "2. Показать все продукты\n"
              << "3. Удалить продукт\n"
              << "4. Изменить продукт\n"
              << "5. Показать суммарную метрику\n"
              << "6. Сравнить метрики двух продуктов\n"
              << "7. Добавить копию продукта\n"
              << "8. Очистить коллекцию\n"
              << "0. Выход\n"
              << "Введите номер действия: ";
}

int add_product(BankProductCollection& collection) {
    std::cout << "Тип: 1 — вклад, 2 — кредит, 3 — карта: ";
    int type;
    if (!(std::cin >> type)) {
        return VALUE_ERROR;
    }
    BankProduct* product = nullptr;
    switch (type) {
        case 1: product = new Deposit(); break;
        case 2: product = new Credit(); break;
        case 3: product = new Card(); break;
        default: throw std::invalid_argument("Неизвестный тип продукта");
    }
    try {
        input_product(*product);
        collection.add(product);
    } catch (...) {
        delete product;
        throw;
    }
    std::cout << "Продукт добавлен.\n";
    return SUCCESS;
}

int output_collection(const BankProductCollection& collection) {
    if (collection.empty()) {
        std::cout << "Коллекция пуста.\n";
    }
    for (std::size_t i = 0; i < collection.size(); ++i) {
        const BankProduct& product = collection.at(i);
        std::cout << i + 1 << ". " << product
                  << " | Метрика: " << static_cast<double>(product) << '\n';
    }
    return SUCCESS;
}

int remove_product(BankProductCollection& collection) {
    collection.remove(input_index(collection));
    std::cout << "Продукт удалён.\n";
    return SUCCESS;
}

int edit_product(BankProductCollection& collection) {
    BankProduct& product = collection.at(input_index(collection));
    input_product(product);
    std::cout << "Продукт изменён.\n";
    return SUCCESS;
}

int output_total(const BankProductCollection& collection) {
    std::cout << "Суммарная метрика: " << collection.totalMetric() << '\n';
    return SUCCESS;
}

int compare_products(const BankProductCollection& collection) {
    std::cout << "Первый продукт. ";
    const BankProduct& first = collection.at(input_index(collection));
    std::cout << "Второй продукт. ";
    const BankProduct& second = collection.at(input_index(collection));
    std::cout << "Метрики: " << first.metric() << " и " << second.metric() << '\n';
    std::cout << (first == second ? "Метрики равны с заданной точностью.\n"
                                 : "Метрики различаются.\n");
    return SUCCESS;
}

int clone_product(BankProductCollection& collection) {
    BankProduct* copy = collection.at(input_index(collection)).clone();
    try {
        collection.add(copy);
    } catch (...) {
        delete copy;
        throw;
    }
    std::cout << "Независимая копия добавлена.\n";
    return SUCCESS;
}
