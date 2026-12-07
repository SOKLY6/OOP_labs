#pragma once

#include "set_geo_coordinate.h"

enum ErrorCode {
    SUCCESS = 0,
    VALUE_ERROR = 1,
    ALLOCATION_MEMORY_ERROR = 2
};

void begin_programm();
void menu();
int input_coordinate(GeoCoordinate& coordinate);
int input_set(GeoCoordinateSet& set);
int output_set(const GeoCoordinateSet& set);
int add_coordinate(GeoCoordinateSet& set);
int remove_coordinate(GeoCoordinateSet& set);
int contains_coordinate(const GeoCoordinateSet& set);
int perform_set_operation(int command);
