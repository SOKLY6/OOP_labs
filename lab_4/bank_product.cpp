#include <iostream>
#include <cmath>

#include "bank_product.h"

BankProduct::operator double() const{
    return this->metric();
}

bool BankProduct::operator==(const BankProduct& other) const{
    return std::abs(this->metric() - other.metric()) < BANK_PRODUCT_EPS;
}

bool BankProduct::operator!=(const BankProduct& other) const{
    return !((*this) == other);
}

std::ostream& operator<<(std::ostream& out, const BankProduct& product){
    product.print(out);
    return out;
}

std::istream& operator>>(std::istream& in, BankProduct& product){
    product.read(in);
    return in;
}