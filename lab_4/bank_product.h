#pragma once

#include <iostream>

inline constexpr double BANK_PRODUCT_EPS = 1e-12;

class BankProduct {
    public:
        virtual ~BankProduct() = default;

        virtual double metric() const = 0;
        virtual void print(std::ostream& out) const = 0;
        virtual void read(std::istream& in) = 0;

        virtual BankProduct* clone() const = 0;

        explicit operator double() const;
        bool operator==(const BankProduct& other) const;
        bool operator!=(const BankProduct& other) const;
};

std::ostream& operator<<(std::ostream& out, const BankProduct& product);
std::istream& operator>>(std::istream& in, BankProduct& product);
