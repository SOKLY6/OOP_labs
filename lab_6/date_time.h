#pragma once

#include <chrono>
#include <string>

using DateTime = std::chrono::sys_seconds;

DateTime parse_date(const std::string& text);
std::string format_date(DateTime value);
DateTime current_time();
void validate_date(DateTime value);
