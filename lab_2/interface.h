#pragma once

#include "polynomial.h"

enum ErrorCode {
    SUCCESS = 0,
    VALUE_ERROR = 1,
    ALLOCATION_MEMORY_ERROR = 2
};

void begin_programm();
void menu();
int input_polynomial(Polynomial& polynomial);
int output_polynomial(const Polynomial& polynomial);
int normalize_polynomial(Polynomial& polynomial);
int add_two_polynomials();
int multiply_two_polynomials();
int evaluate_polynomial(const Polynomial& polynomial);
int integrate_polynomial(const Polynomial& polynomial);
