#pragma once

#include <string>

#include "route_tree.h"

enum ErrorCode {
    SUCCESS = 0,
    VALUE_ERROR = 1,
    ALLOCATION_MEMORY_ERROR = 2
};

void begin_programm();
void menu();
std::string input_line(const char* prompt);
int input_command();
double input_number(const char* prompt);
void input_route(Route& route);
void add_route(RouteTree& tree);
void find_route(const RouteTree& tree);
void remove_route(RouteTree& tree);
void output_tree(const RouteTree& tree, bool reverse = false);
void select_routes(const RouteTree& tree, RouteSelection& selection);
void demonstrate();
