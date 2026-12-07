#include <iostream>
#include <cmath>
#include <stdexcept>
#include <string>

#include "card.h"


Card::Card() : spending_(0.0), rate_(0.0) {}

Card::Card(double spending, double rate) {
    if (spending < 0.0) {
        throw std::invalid_argument("Расход не может быть отрицательным числом");
    }
    if (!(0.0 <= rate and rate <= 100.0)) {
        throw std::invalid_argument("Кешбек это процент от 0% до 100%");
    }
    this->spending_ = spending;
    this->rate_ = rate;
}

double Card::GetSpending() const{
    return this->spending_;
}

double Card::GetRate() const{
    return this->rate_;
}

bool Card::hasCashback() const{
    return std::abs(this->rate_ - 0.0) >= BANK_PRODUCT_EPS;
}

double Card::metric() const{
    return this->spending_ * this->rate_ / 100.0;
}

void Card::print(std::ostream& out) const{
    out << "Card " << this->spending_ << " " << this->rate_;
}

void Card::read(std::istream& in){
    std::string name;
    double spending;
    double rate;

    if (!(in >> name >> spending >> rate)) {
        throw std::invalid_argument("Не удалось прочитать карту: ожидается Card расходы ставка");
    }
    if (name != "Card") {
        throw std::invalid_argument("Неверное имя класса: ожидается Card");
    }
    *this = Card(spending, rate);
}

Card* Card::clone() const{
    return new Card(*this);
}
