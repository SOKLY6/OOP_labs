#include "models/session.h"

#include <stdexcept>
#include <utility>

Session::Session(int id, std::string film, DateTime start, DateTime end)
    : id_(id), film_(std::move(film)), start_(start), end_(end) {
    validate_date(start);
    validate_date(end);
    if (id <= 0 or this->film_.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("Нужны положительный ID и название фильма");
    }
    if (end <= start) {
        throw std::invalid_argument("Окончание сеанса должно быть позже начала");
    }
}

int Session::GetId() const { return this->id_; }
const std::string& Session::GetFilm() const { return this->film_; }
DateTime Session::GetStart() const { return this->start_; }
DateTime Session::GetEnd() const { return this->end_; }
