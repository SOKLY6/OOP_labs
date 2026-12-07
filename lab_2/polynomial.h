#pragma once

#include <iostream>

class Polynomial {
    private:
        double* polynom_;
        int degree_;
    public:
        Polynomial();
        Polynomial(const double* polynom, int degree);
        Polynomial(const Polynomial& other);
        Polynomial(Polynomial&& other);
        ~Polynomial();

        int GetDegree() const;
        const double* GetPolynom() const;
        void Trim();
        void swap(Polynomial& other);
        double evaluate(double x) const;
        double definite_integral(double a, double b) const;
        void print(std::ostream& out) const;

        Polynomial& operator=(Polynomial other);
        Polynomial operator+(const Polynomial& other) const;
        Polynomial operator*(const Polynomial& other) const;
};
