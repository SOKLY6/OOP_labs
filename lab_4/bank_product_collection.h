#pragma once

#include <cstddef>
#include <vector>

#include "bank_product.h"

class BankProductCollection {
    private:
        std::vector<BankProduct*> products_;

    public:
        BankProductCollection();
        BankProductCollection(const BankProductCollection& other);
        BankProductCollection(BankProductCollection&& other) noexcept;
        ~BankProductCollection();

        BankProductCollection& operator=(const BankProductCollection& other);
        BankProductCollection& operator=(BankProductCollection&& other) noexcept;
        void swap(BankProductCollection& other) noexcept;

        std::size_t size() const;
        bool empty() const;
        double totalMetric() const;

        void add(BankProduct* product);

        void remove(std::size_t index);
        void clear() noexcept;

        BankProduct& at(std::size_t index);
        const BankProduct& at(std::size_t index) const;
};
