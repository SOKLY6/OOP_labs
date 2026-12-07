#pragma once

#include "bank_product_collection.h"

enum ErrorCode {
    SUCCESS = 0,
    VALUE_ERROR = 1,
    ALLOCATION_MEMORY_ERROR = 2
};

void begin_programm();
void menu();
int add_product(BankProductCollection& collection);
int output_collection(const BankProductCollection& collection);
int remove_product(BankProductCollection& collection);
int edit_product(BankProductCollection& collection);
int output_total(const BankProductCollection& collection);
int compare_products(const BankProductCollection& collection);
int clone_product(BankProductCollection& collection);
