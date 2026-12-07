#pragma once

#include "bank_product.h"

class Card : public BankProduct {
    private:
        double spending_;
        double rate_;

    public:
        Card();
        Card(double spending, double rate);

        double GetSpending() const;
        double GetRate() const;
        bool hasCashback() const;

        double metric() const override;
        void print(std::ostream& out) const override;
        void read(std::istream& in) override;
        Card* clone() const override;
};
