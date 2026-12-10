#include "service/factory.h"

#include <sstream>
#include <stdexcept>
#include <utility>

AbonementFactory::~AbonementFactory() = default;
CriterionFactory::~CriterionFactory() = default;

int parse_integer(const std::string& text) {
    std::istringstream input(text);
    int value;
    if (not (input >> value)) { throw std::invalid_argument("Ожидается целое число"); }
    input >> std::ws;
    if (not input.eof()) { throw std::invalid_argument("Лишние символы после числа"); }
    return value;
}

double parse_number(const std::string& text) {
    std::istringstream input(text);
    double value;
    if (not (input >> value)) { throw std::invalid_argument("Ожидается число"); }
    input >> std::ws;
    if (not input.eof()) { throw std::invalid_argument("Лишние символы после числа"); }
    return value;
}

std::string_view MonthlyFactory::name() const { return "Месячный: 30 дней, 10 посещений"; }
std::unique_ptr<Abonement> MonthlyFactory::create(int id, std::string owner, double price,
                                                DateTime registered) const {
    return std::make_unique<MonthlyAbonement>(id, std::move(owner), price, registered);
}
std::string_view AnnualFactory::name() const { return "Годовой: 365 дней, без лимита"; }
std::unique_ptr<Abonement> AnnualFactory::create(int id, std::string owner, double price,
                                               DateTime registered) const {
    return std::make_unique<AnnualAbonement>(id, std::move(owner), price, registered);
}

std::string_view VisitsFactory::name() const { return "Число посещений не меньше заданного"; }
std::string_view VisitsFactory::prompt() const { return "Минимальное число посещений: "; }
std::unique_ptr<AbonementCriterion> VisitsFactory::create(const std::string& value) const {
    int minimum = parse_integer(value);
    if (minimum < 0) { throw std::invalid_argument("Число посещений не может быть отрицательным"); }
    return std::make_unique<VisitsCriterion>(static_cast<std::size_t>(minimum));
}
std::string_view PriceFactory::name() const { return "Цена не выше заданной"; }
std::string_view PriceFactory::prompt() const { return "Максимальная цена: "; }
std::unique_ptr<AbonementCriterion> PriceFactory::create(const std::string& value) const {
    return std::make_unique<PriceCriterion>(parse_number(value));
}
std::string_view ActiveFactory::name() const { return "Срок действует на указанную дату"; }
std::string_view ActiveFactory::prompt() const { return "Дата (ГГГГ-ММ-ДД ЧЧ:ММ, UTC): "; }
std::unique_ptr<AbonementCriterion> ActiveFactory::create(const std::string& value) const {
    return std::make_unique<ActiveCriterion>(parse_date(value));
}
