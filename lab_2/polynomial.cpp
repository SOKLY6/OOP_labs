#include "polynomial.h"

#include <cstddef>
#include <iostream>
#include <utility>

Polynomial::Polynomial() : polynom_(nullptr), degree_(-1) {}

Polynomial::Polynomial(const double* polynom, int degree)
    : polynom_(nullptr), degree_(degree) {
    if (degree < 0 || polynom == nullptr) {
        degree_ = -1;
        return;
    }
    std::size_t size = degree_;
    ++size;
    polynom_ = new double[size];
    for (std::size_t i = 0; i < size; ++i) {
        polynom_[i] = polynom[i];
    }
}

Polynomial::Polynomial(const Polynomial& other)
    : Polynomial(other.polynom_, other.degree_) {}

Polynomial::Polynomial(Polynomial&& other)
    : polynom_(other.polynom_), degree_(other.degree_) {
    other.polynom_ = nullptr;
    other.degree_ = -1;
}

Polynomial::~Polynomial() {
    delete[] polynom_;
    polynom_ = nullptr;
}

int Polynomial::GetDegree() const {
    return degree_;
}

const double* Polynomial::GetPolynom() const {
    return polynom_;
}

void Polynomial::Trim() {
    int new_degree = degree_;
    while (new_degree >= 0 && std::abs(polynom_[new_degree] - 0.0) < 1e-12) {
        --new_degree;
    }
    if (new_degree == degree_) {
        return;
    }
    double* new_polynom = nullptr;
    if (new_degree >= 0) {
        std::size_t size = new_degree;
        ++size;
        new_polynom = new double[size];
        for (std::size_t i = 0; i < size; ++i) {
            new_polynom[i] = polynom_[i];
        }
    }
    delete[] polynom_;
    polynom_ = new_polynom;
    degree_ = new_degree;
}

void Polynomial::swap(Polynomial& other) {
    std::swap(polynom_, other.polynom_);
    std::swap(degree_, other.degree_);
}

Polynomial& Polynomial::operator=(Polynomial other) {
    swap(other);
    return *this;
}

double Polynomial::evaluate(double x) const {
    double result = 0.0;
    for (int i = degree_; i >= 0; --i) {
        result = result * x + polynom_[i];
    }
    return result;
}

double Polynomial::definite_integral(double a, double b) const {
    if (degree_ == -1 || std::abs(b - a) < 1e-12) {
        return 0.0;
    }
    double value_a = 0.0;
    double value_b = 0.0;
    for (int i = degree_; i >= 0; --i) {
        double coefficient = polynom_[i] / (i + 1.0);
        value_a = value_a * a + coefficient;
        value_b = value_b * b + coefficient;
    }
    return value_b * b - value_a * a;
}

void Polynomial::print(std::ostream& out) const {
    if (degree_ == -1) {
        out << '0';
        return;
    }
    std::size_t size = degree_;
    ++size;
    for (std::size_t i = 0; i < size; ++i) {
        if (i > 0) {
            out << ' ';
        }
        out << polynom_[i];
    }
}

Polynomial Polynomial::operator+(const Polynomial& other) const {
    Polynomial result;
    int degree = degree_ > other.degree_ ? degree_ : other.degree_;
    if (degree == -1) {
        return result;
    }
    std::size_t size = degree;
    ++size;
    std::size_t first_size = 0;
    std::size_t second_size = 0;
    if (degree_ >= 0) {
        first_size = degree_;
        ++first_size;
    }
    if (other.degree_ >= 0) {
        second_size = other.degree_;
        ++second_size;
    }
    result.polynom_ = new double[size]{};
    result.degree_ = degree;
    for (std::size_t i = 0; i < size; ++i) {
        if (i < first_size) {
            result.polynom_[i] += polynom_[i];
        }
        if (i < second_size) {
            result.polynom_[i] += other.polynom_[i];
        }
    }
    result.Trim();
    return result;
}

Polynomial Polynomial::operator*(const Polynomial& other) const {
    Polynomial result;
    if (degree_ == -1 || other.degree_ == -1) {
        return result;
    }
    int degree = degree_ + other.degree_;
    std::size_t size = degree;
    ++size;
    std::size_t first_size = degree_;
    ++first_size;
    std::size_t second_size = other.degree_;
    ++second_size;
    result.polynom_ = new double[size]{};
    result.degree_ = degree;
    for (std::size_t i = 0; i < first_size; ++i) {
        for (std::size_t j = 0; j < second_size; ++j) {
            result.polynom_[i + j] += polynom_[i] * other.polynom_[j];
        }
    }
    result.Trim();
    return result;
}
