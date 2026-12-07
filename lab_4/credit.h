#pragma once

#include "bank_product.h"

class Credit : public BankProduct {
    private:
        double sum_;
        double rate_;
        double years_;
        bool annuity_;

    public:
        Credit();
        Credit(double sum, double rate, double years, bool annuity);

        double GetSum() const;
        double GetRate() const;
        double GetYears() const;
        bool isAnnuity() const;

        double metric() const override;
        void print(std::ostream& out) const override;
        void read(std::istream& in) override;
        Credit* clone() const override;
};
