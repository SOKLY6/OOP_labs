#include <stdexcept>

#include "bank_product_collection.h"


BankProductCollection::BankProductCollection() = default;

BankProductCollection::BankProductCollection(const BankProductCollection& other) {
    this->products_.reserve(other.size());
    try {
        for (const BankProduct* product : other.products_) {
            this->products_.push_back(product->clone());
        }
    } catch (...) {
        this->clear();
        throw;
    }
}

BankProductCollection::BankProductCollection(BankProductCollection&& other) noexcept {
    this->swap(other);
}

BankProductCollection::~BankProductCollection() {
    this->clear();
}

BankProductCollection& BankProductCollection::operator=(const BankProductCollection& other) {
    if (this != &other) {
        BankProductCollection copy(other);
        this->swap(copy);
    }
    return *this;
}

BankProductCollection& BankProductCollection::operator=(BankProductCollection&& other) noexcept {
    if (this != &other) {
        this->clear();
        this->swap(other);
    }
    return *this;
}

void BankProductCollection::swap(BankProductCollection& other) noexcept {
    this->products_.swap(other.products_);
}

std::size_t BankProductCollection::size() const {
    return this->products_.size();
}

bool BankProductCollection::empty() const {
    return this->products_.empty();
}

double BankProductCollection::totalMetric() const {
    double total = 0.0;
    for (const BankProduct* product : this->products_) {
        total += product->metric();
    }
    return total;
}

void BankProductCollection::add(BankProduct* product) {
    if (product == nullptr) {
        throw std::invalid_argument("Нельзя добавить nullptr в коллекцию");
    }
    for (const BankProduct* current : this->products_) {
        if (current == product) {
            throw std::invalid_argument("Этот объект уже принадлежит коллекции");
        }
    }
    this->products_.push_back(product);
}

void BankProductCollection::remove(std::size_t index) {
    BankProduct* product = this->products_.at(index);
    this->products_.erase(this->products_.begin() + index);
    delete product;
}

void BankProductCollection::clear() noexcept {
    for (BankProduct* product : this->products_) {
        delete product;
    }
    this->products_.clear();
}

BankProduct& BankProductCollection::at(std::size_t index) {
    return *this->products_.at(index);
}

const BankProduct& BankProductCollection::at(std::size_t index) const {
    return *this->products_.at(index);
}
