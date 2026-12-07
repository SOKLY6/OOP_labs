#include <iostream>
#include <cmath>
#include <stdexcept>
#include <string>

#include "credit.h"


Credit::Credit() : sum_(0.0), rate_(0.0), years_(1.0), annuity_(false) {}

Credit::Credit(double sum, double rate, double years, bool annuity) {
    if (sum < 0.0) {
        throw std::invalid_argument("Сумма кредита должна быть неотрицательной");
    }
    if (rate < 0.0) {
        throw std::invalid_argument("Ставка кредита должна быть неотрицательной");
    }
    if (years <= 0.0) {
        throw std::invalid_argument("Срок кредита должен быть положительным");
    }
    this->sum_ = sum;
    this->rate_ = rate;
    this->years_ = years;
    this->annuity_ = annuity;
}

double Credit::GetSum() const{
    return this->sum_;
}

double Credit::GetRate() const{
    return this->rate_;
}

double Credit::GetYears() const{
    return this->years_;
}

bool Credit::isAnnuity() const{
    return this->annuity_;
}

double Credit::metric() const{
    if (!this->annuity_) {
        return this->sum_ * this->rate_ / 100.0;
    }
    if (this->rate_ == 0.0) {
        return this->sum_ / this->years_;
    }
    double monthly_rate = this->rate_ / 1200.0;
    double months = this->years_ * 12.0;
    double payment = this->sum_ * monthly_rate /
        (1.0 - std::pow(1.0 + monthly_rate, -months));
    return 12.0 * payment;
}

void Credit::print(std::ostream& out) const{
    out << "Credit " << this->sum_ << " " << this->rate_ << " "
        << this->years_ << " " << static_cast<int>(this->annuity_);
}

void Credit::read(std::istream& in){
    std::string name;
    double sum;
    double rate;
    double years;
    int annuity;

    if (!(in >> name >> sum >> rate >> years >> annuity)) {
        throw std::invalid_argument("Не удалось прочитать кредит: ожидается Credit сумма ставка срок аннуитет");
    }
    if (name != "Credit") {
        throw std::invalid_argument("Неверное имя класса: ожидается Credit");
    }
    *this = Credit(sum, rate, years, annuity != 0);
}

Credit* Credit::clone() const{
    return new Credit(*this);
}
