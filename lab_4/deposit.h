#pragma once

#include "bank_product.h"

class Deposit : public BankProduct {
    private:
        double sum_;
        double rate_;
        double years_;
        bool cumulative_;

    public:
        Deposit();
        Deposit(double sum, double rate, double years, bool cumulative);

        double GetSum() const;
        double GetRate() const;
        double GetYears() const;
        bool isCumulative() const;

        double metric() const override;
        void print(std::ostream& out) const override;
        void read(std::istream& in) override;
        Deposit* clone() const override;
};
