#include <iostream>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>

#include "geo_coordinate.h"
#include "set_geo_coordinate.h"

GeoCoordinateSet::GeoCoordinateSet()
    : array_(nullptr), capacity_(0), len_(0) {
}

GeoCoordinateSet::GeoCoordinateSet(const GeoCoordinate* array, std::size_t len)
    : GeoCoordinateSet() {
    if (len == 0) {
        return;
    }
    if (array == nullptr) {
        throw std::invalid_argument("Передан nullptr при ненулевой длине массива");
    }
    this->capacity_ = len * 2;
    this->array_ = new GeoCoordinate[this->capacity_];

    for (std::size_t i = 0; i < len; ++i) {
        this->add(array[i]);
    }
}

GeoCoordinateSet::GeoCoordinateSet(const GeoCoordinateSet& other)
    : array_(nullptr), capacity_(other.capacity_), len_(other.len_) {
    if (this->capacity_ > 0) {
        this->array_ = new GeoCoordinate[this->capacity_];
        for (std::size_t i = 0; i < this->len_; ++i) {
            this->array_[i] = other.array_[i];
        }
    }
}

GeoCoordinateSet::GeoCoordinateSet(GeoCoordinateSet&& other) noexcept
    : array_(other.array_), capacity_(other.capacity_), len_(other.len_) {
    other.array_ = nullptr;
    other.capacity_ = 0;
    other.len_ = 0;
}

GeoCoordinateSet::~GeoCoordinateSet() {
    delete[] this->array_;
}

std::size_t GeoCoordinateSet::size() const {
    return this->len_;
}

const GeoCoordinate* GeoCoordinateSet::GetArray() const {
    return this->array_;
}

const GeoCoordinate* GeoCoordinateSet::begin() const {
    return this->array_;
}

const GeoCoordinate* GeoCoordinateSet::end() const {
    if (this->len_ == 0) {
        return this->array_;
    }
    return this->array_ + this->len_;
}

GeoCoordinateSet& GeoCoordinateSet::operator=(const GeoCoordinateSet& other) {
    if (this != &other) {
        GeoCoordinateSet copy(other);
        this->swap(copy);
    }
    return *this;
}

GeoCoordinateSet& GeoCoordinateSet::operator=(GeoCoordinateSet&& other) noexcept {
    if (this != &other) {
        delete[] this->array_;

        this->array_ = other.array_;
        this->capacity_ = other.capacity_;
        this->len_ = other.len_;

        other.array_ = nullptr;
        other.capacity_ = 0;
        other.len_ = 0;
    }
    return *this;
}

void GeoCoordinateSet::swap(GeoCoordinateSet& other) noexcept {
    std::swap(this->array_, other.array_);
    std::swap(this->capacity_, other.capacity_);
    std::swap(this->len_, other.len_);
}

std::size_t GeoCoordinateSet::binary_search(const GeoCoordinate& coordinate) const {
    std::size_t left = 0;
    std::size_t right = this->len_;
    while (left < right) {
        std::size_t middle = left + (right - left) / 2;
        if (this->array_[middle] < coordinate) {
            left = middle + 1;
        } else {
            right = middle;
        }
    }
    return left;
}

bool GeoCoordinateSet::add(const GeoCoordinate& coordinate) {
    std::size_t left = this->binary_search(coordinate);
    if (left < this->len_ and this->array_[left] == coordinate) {
        return false;
    }
    if (this->len_ == this->capacity_) {
        std::size_t new_capacity = 1;
        if (this->capacity_ > 0) {
            new_capacity = this->capacity_ * 2;
        }
        GeoCoordinate* new_array = new GeoCoordinate[new_capacity];
        for (std::size_t i = 0; i < this->len_; ++i) {
            new_array[i] = this->array_[i];
        }
        delete[] this->array_;
        this->array_ = new_array;
        this->capacity_ = new_capacity;
    }
    for (std::size_t j = this->len_; j > left; --j) {
        this->array_[j] = this->array_[j - 1];
    }
    this->array_[left] = coordinate;
    ++this->len_;
    return true;
}

bool GeoCoordinateSet::remove(const GeoCoordinate& coordinate) {
    std::size_t left = this->binary_search(coordinate);
    if (left == this->len_ or !(this->array_[left] == coordinate)) {
        return false;
    }
    for (std::size_t i = left; i + 1 < this->len_; ++i) {
        this->array_[i] = this->array_[i + 1];
    }
    --this->len_;
    return true;
}

bool GeoCoordinateSet::contains(const GeoCoordinate& coordinate) const {
    std::size_t position = this->binary_search(coordinate);
    return position < this->len_ and this->array_[position] == coordinate;
}

bool GeoCoordinateSet::operator()(const GeoCoordinate& coordinate) const {
    return this->contains(coordinate);
}

bool GeoCoordinateSet::empty() const {
    return this->len_ == 0;
}

GeoCoordinateSet& GeoCoordinateSet::operator+=(const GeoCoordinate& coordinate) {
    this->add(coordinate);
    return *this;
}

GeoCoordinateSet& GeoCoordinateSet::operator-=(const GeoCoordinate& coordinate) {
    this->remove(coordinate);
    return *this;
}

GeoCoordinateSet GeoCoordinateSet::operator|(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    result.capacity_ = this->len_ + other.len_;
    if (result.capacity_ == 0) {
        return result;
    }
    result.array_ = new GeoCoordinate[result.capacity_];

    std::size_t i = 0;
    std::size_t j = 0;
    while (i < this->len_ and j < other.len_) {
        if (this->array_[i] == other.array_[j]) {
            result.array_[result.len_] = this->array_[i];
            ++i;
            ++j;
        } else if (this->array_[i] < other.array_[j]) {
            result.array_[result.len_] = this->array_[i];
            ++i;
        } else {
            result.array_[result.len_] = other.array_[j];
            ++j;
        }
        ++result.len_;
    }
    while (i < this->len_) {
        result.array_[result.len_] = this->array_[i];
        ++result.len_;
        ++i;
    }
    while (j < other.len_) {
        result.array_[result.len_] = other.array_[j];
        ++result.len_;
        ++j;
    }
    return result;
}

GeoCoordinateSet GeoCoordinateSet::operator&(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    result.capacity_ = this->len_;
    if (other.len_ < result.capacity_) {
        result.capacity_ = other.len_;
    }
    if (result.capacity_ == 0) {
        return result;
    }
    result.array_ = new GeoCoordinate[result.capacity_];

    std::size_t i = 0;
    std::size_t j = 0;
    while (i < this->len_ and j < other.len_) {
        if (this->array_[i] == other.array_[j]) {
            result.array_[result.len_] = this->array_[i];
            ++result.len_;
            ++i;
            ++j;
        } else if (this->array_[i] < other.array_[j]) {
            ++i;
        } else {
            ++j;
        }
    }
    return result;
}

GeoCoordinateSet GeoCoordinateSet::operator-(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    result.capacity_ = this->len_;
    if (result.capacity_ == 0) {
        return result;
    }
    result.array_ = new GeoCoordinate[result.capacity_];

    std::size_t i = 0;
    std::size_t j = 0;
    while (i < this->len_ and j < other.len_) {
        if (this->array_[i] == other.array_[j]) {
            ++i;
            ++j;
        } else if (this->array_[i] < other.array_[j]) {
            result.array_[result.len_] = this->array_[i];
            ++result.len_;
            ++i;
        } else {
            ++j;
        }
    }
    while (i < this->len_) {
        result.array_[result.len_] = this->array_[i];
        ++result.len_;
        ++i;
    }
    return result;
}

bool GeoCoordinateSet::operator==(const GeoCoordinateSet& other) const {
    if (this->len_ != other.len_) {
        return false;
    }
    const GeoCoordinate* current = other.begin();
    for (const GeoCoordinate& coordinate : *this) {
        if (!(coordinate == *current)) {
            return false;
        }
        ++current;
    }
    return true;
}

bool GeoCoordinateSet::operator!=(const GeoCoordinateSet& other) const {
    return !this->operator==(other);
}

bool GeoCoordinateSet::operator<=(const GeoCoordinateSet& other) const {
    if (this->len_ > other.len_) {
        return false;
    }
    const GeoCoordinate* current = other.begin();
    const GeoCoordinate* finish = other.end();
    for (const GeoCoordinate& coordinate : *this) {
        while (current != finish and *current < coordinate) {
            ++current;
        }
        if (current == finish or !(coordinate == *current)) {
            return false;
        }
        ++current;
    }
    return true;
}

std::ostream& operator<<(std::ostream& out, const GeoCoordinateSet& set) {
    if (set.empty()) {
        return out << "{}";
    }
    out << "{ ";
    bool first = true;
    for (const GeoCoordinate& coordinate : set) {
        if (!first) {
            out << ", ";
        }
        out << coordinate;
        first = false;
    }
    return out << " }";
}
