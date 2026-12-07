#include <iostream>
#include <cmath>
#include <stdexcept>
#include <string>

#include "deposit.h"


Deposit::Deposit() : sum_(0.0), rate_(0.0), years_(1.0), cumulative_(false) {}

Deposit::Deposit(double sum, double rate, double years, bool cumulative) {
    if (sum < 0.0) {
        throw std::invalid_argument("Сумма вклада должна быть неотрицательной");
    }
    if (rate < 0.0) {
        throw std::invalid_argument("Ставка вклада должна быть неотрицательной");
    }
    if (years <= 0.0) {
        throw std::invalid_argument("Срок вклада должен быть положительным");
    }
    this->sum_ = sum;
    this->rate_ = rate;
    this->years_ = years;
    this->cumulative_ = cumulative;
}

double Deposit::GetSum() const{
    return this->sum_;
}

double Deposit::GetRate() const{
    return this->rate_;
}

double Deposit::GetYears() const{
    return this->years_;
}

bool Deposit::isCumulative() const{
    return this->cumulative_;
}

double Deposit::metric() const{
    double rate = this->rate_ / 100.0;
    if (!this->cumulative_) {
        return this->sum_ * rate;
    }
    return this->sum_ * (std::pow(1.0 + rate, this->years_) - 1.0) / this->years_;
}

void Deposit::print(std::ostream& out) const{
    out << "Deposit " << this->sum_ << " " << this->rate_ << " "
        << this->years_ << " " << static_cast<int>(this->cumulative_);
}

void Deposit::read(std::istream& in){
    std::string name;
    double sum;
    double rate;
    double years;
    int cumulative;

    if (!(in >> name >> sum >> rate >> years >> cumulative)) {
        throw std::invalid_argument("Не удалось прочитать вклад: ожидается Deposit сумма ставка срок капитализация");
    }
    if (name != "Deposit") {
        throw std::invalid_argument("Неверное имя класса: ожидается Deposit");
    }
    *this = Deposit(sum, rate, years, cumulative != 0);
}

Deposit* Deposit::clone() const{
    return new Deposit(*this);
}
