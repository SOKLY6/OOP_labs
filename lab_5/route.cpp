#include "route.h"

#include <limits>
#include <ostream>
#include <stdexcept>
#include <utility>

std::size_t Route::alive_count_ = 0;

Route::Route() : Route(0.0) {}

Route::Route(double length) : Route("", length, 0.0) {}

Route::Route(std::string name, double length, double time)
    : name_(std::move(name)), length_(length), time_(time) {
    if (!(0.0 <= length && length <= std::numeric_limits<double>::max())) {
        throw std::invalid_argument("Длина должна быть неотрицательным конечным числом");
    }
    if (!(0.0 <= time && time <= std::numeric_limits<double>::max())) {
        throw std::invalid_argument("Время должно быть неотрицательным конечным числом");
    }
    ++Route::alive_count_;
}

Route::Route(const Route& other)
    : name_(other.name_), length_(other.length_), time_(other.time_) {
    ++Route::alive_count_;
}

Route::Route(Route&& other) noexcept
    : name_(std::move(other.name_)),
      length_(std::exchange(other.length_, 0.0)),
      time_(std::exchange(other.time_, 0.0)) {
    ++Route::alive_count_;
}

Route::~Route() {
    --Route::alive_count_;
}

Route& Route::operator=(const Route& other) {
    if (this != &other) {
        Route copy(other);
        this->swap(copy);
    }
    return *this;
}

Route& Route::operator=(Route&& other) noexcept {
    if (this != &other) {
        this->name_ = std::move(other.name_);
        this->length_ = std::exchange(other.length_, 0.0);
        this->time_ = std::exchange(other.time_, 0.0);
    }
    return *this;
}

void Route::swap(Route& other) noexcept {
    this->name_.swap(other.name_);
    std::swap(this->length_, other.length_);
    std::swap(this->time_, other.time_);
}

const std::string& Route::GetName() const {
    return this->name_;
}

double Route::GetLength() const {
    return this->length_;
}

double Route::GetTime() const {
    return this->time_;
}

std::size_t Route::GetAliveCount() {
    return Route::alive_count_;
}

bool Route::operator<(const Route& other) const {
    return this->length_ < other.length_;
}

bool Route::operator==(const Route& other) const {
    return this->length_ == other.length_;
}

std::ostream& operator<<(std::ostream& out, const Route& route) {
    return out << route.GetName() << ' ' << route.GetLength() << ' ' << route.GetTime();
}
