#pragma once

#include <iostream>

#include "str_ops.h"


void begin_programm();
void menu();
int input_str(char* buf_str);
int output_str(char* buf_str);
int output_len_str(char* buf_str);
int input_and_output_str(char*& buf_str);
int input_and_output_substr(char*& buf_str);
int compare_two_strings();