#include "route_selection.h"

#include <limits>
#include <ostream>
#include <stdexcept>
#include <utility>

RouteSelection::RouteSelection() : array_(nullptr), size_(0), capacity_(0) {}

RouteSelection::RouteSelection(const RouteSelection& other)
    : array_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (this->capacity_ > 0) {
        this->array_ = std::make_unique<std::weak_ptr<const Route>[]>(this->capacity_);
        for (std::size_t i = 0; i < this->size_; ++i) {
            this->array_[i] = other.array_[i];
        }
    }
}

RouteSelection::RouteSelection(RouteSelection&& other) noexcept
    : array_(std::move(other.array_)),
      size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {}

RouteSelection::~RouteSelection() = default;

RouteSelection& RouteSelection::operator=(const RouteSelection& other) {
    if (this != &other) {
        RouteSelection copy(other);
        this->swap(copy);
    }
    return *this;
}

RouteSelection& RouteSelection::operator=(RouteSelection&& other) noexcept {
    if (this != &other) {
        this->array_ = std::move(other.array_);
        this->size_ = std::exchange(other.size_, 0);
        this->capacity_ = std::exchange(other.capacity_, 0);
    }
    return *this;
}

void RouteSelection::swap(RouteSelection& other) noexcept {
    this->array_.swap(other.array_);
    std::swap(this->size_, other.size_);
    std::swap(this->capacity_, other.capacity_);
}

std::size_t RouteSelection::size() const {
    return this->size_;
}

std::size_t RouteSelection::capacity() const {
    return this->capacity_;
}

bool RouteSelection::empty() const {
    return this->size_ == 0;
}

std::weak_ptr<const Route> RouteSelection::at(std::size_t index) const {
    if (index >= this->size_) {
        throw std::out_of_range("Нет элемента выборки с таким индексом");
    }
    return this->array_[index];
}

void RouteSelection::add(std::weak_ptr<const Route> route) {
    if (this->size_ == this->capacity_) {
        if (this->capacity_ > std::numeric_limits<std::size_t>::max() / 2) {
            throw std::length_error("Достигнута предельная вместимость выборки");
        }
        std::size_t new_capacity = this->capacity_ == 0 ? 1 : this->capacity_ * 2;
        auto new_array = std::make_unique<std::weak_ptr<const Route>[]>(new_capacity);
        for (std::size_t i = 0; i < this->size_; ++i) {
            new_array[i] = std::move(this->array_[i]);
        }
        this->array_ = std::move(new_array);
        this->capacity_ = new_capacity;
    }
    this->array_[this->size_] = std::move(route);
    ++this->size_;
}

std::ostream& operator<<(std::ostream& out, const RouteSelection& selection) {
    out << selection.size() << '\n';
    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (auto route = selection.at(i).lock()) {
            out << *route << '\n';
        } else {
            out << "[маршрут удалён]\n";
        }
    }
    return out;
}
