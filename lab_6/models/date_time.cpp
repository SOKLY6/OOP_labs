#include "models/date_time.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>

void validate_date(DateTime value) {
    using namespace std::chrono;
    if (value < sys_days(year(1900) / 1 / 1) or value >= sys_days(year(2201) / 1 / 1)) {
        throw std::invalid_argument("Дата должна быть в диапазоне 1900–2200 годов");
    }
}

DateTime parse_date(const std::string& text) {
    if (text.size() != 16 or text[4] != '-' or text[7] != '-' or
        text[10] != ' ' or text[13] != ':') {
        throw std::invalid_argument("Ожидается дата ГГГГ-ММ-ДД ЧЧ:ММ");
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (i != 4 and i != 7 and i != 10 and i != 13 and
            (text[i] < '0' or text[i] > '9')) {
            throw std::invalid_argument("В дате допускаются только цифры и разделители");
        }
    }
    int y = std::stoi(text.substr(0, 4));
    unsigned m = static_cast<unsigned>(std::stoi(text.substr(5, 2)));
    unsigned d = static_cast<unsigned>(std::stoi(text.substr(8, 2)));
    int h = std::stoi(text.substr(11, 2));
    int minute = std::stoi(text.substr(14, 2));
    using namespace std::chrono;
    year_month_day date{year(y), month(m), day(d)};
    if (not date.ok() or h > 23 or minute > 59) {
        throw std::invalid_argument("Несуществующая дата или время");
    }
    DateTime result = sys_days(date) + hours(h) + minutes(minute);
    validate_date(result);
    return result;
}

std::string format_date(DateTime value) {
    validate_date(value);
    using namespace std::chrono;
    auto day = floor<days>(value);
    year_month_day date(day);
    hh_mm_ss time(value - day);
    std::ostringstream out;
    out << std::setfill('0') << std::setw(4) << int(date.year()) << '-'
        << std::setw(2) << unsigned(date.month()) << '-'
        << std::setw(2) << unsigned(date.day()) << ' '
        << std::setw(2) << time.hours().count() << ':'
        << std::setw(2) << time.minutes().count();
    return out.str();
}

DateTime current_time() {
    return std::chrono::floor<std::chrono::minutes>(std::chrono::system_clock::now());
}
