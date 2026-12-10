#include "models/abonement.h"

#include <limits>
#include <stdexcept>
#include <utility>

namespace {

void validate_owner_price(const std::string& owner, double price) {
    if (owner.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("ФИО владельца не должно быть пустым");
    }
    if (not (price >= 0.0 and price <= std::numeric_limits<double>::max())) {
        throw std::invalid_argument("Цена должна быть неотрицательным конечным числом");
    }
}

}

Abonement::Abonement(int id, std::string owner, double price, DateTime registered, int days)
    : id_(id), owner_(std::move(owner)), price_(price), registered_(registered), end_(registered) {
    if (id <= 0 or days <= 0 or days > 3650) {
        throw std::invalid_argument("Неверный ID или срок абонемента");
    }
    validate_date(registered);
    validate_owner_price(this->owner_, price);
    this->end_ = registered + std::chrono::days(days);
    validate_date(this->end_);
}

Abonement::~Abonement() = default;
int Abonement::GetId() const { return this->id_; }
const std::string& Abonement::GetOwner() const { return this->owner_; }
double Abonement::GetPrice() const { return this->price_; }
DateTime Abonement::GetRegistered() const { return this->registered_; }
DateTime Abonement::GetEnd() const { return this->end_; }

bool Abonement::is_active(DateTime date) const noexcept {
    return this->registered_ <= date and date <= this->end_;
}

void Abonement::edit(std::string owner, double price) {
    validate_owner_price(owner, price);
    this->owner_.swap(owner);
    this->price_ = price;
}

MonthlyAbonement::MonthlyAbonement(int id, std::string owner, double price, DateTime registered)
    : Abonement(id, std::move(owner), price, registered, 30), remaining_(10) {}

std::string_view MonthlyAbonement::GetType() const noexcept { return "Месячный"; }
std::optional<std::size_t> MonthlyAbonement::GetRemaining() const noexcept { return this->remaining_; }
bool MonthlyAbonement::is_valid(DateTime start) const noexcept {
    return this->is_active(start) and this->remaining_ > 0;
}
void MonthlyAbonement::register_visit() noexcept { --this->remaining_; }
void MonthlyAbonement::cancel_visit() noexcept { ++this->remaining_; }
std::unique_ptr<Abonement> MonthlyAbonement::clone() const {
    return std::make_unique<MonthlyAbonement>(*this);
}

AnnualAbonement::AnnualAbonement(int id, std::string owner, double price, DateTime registered)
    : Abonement(id, std::move(owner), price, registered, 365) {}

std::string_view AnnualAbonement::GetType() const noexcept { return "Годовой"; }
std::optional<std::size_t> AnnualAbonement::GetRemaining() const noexcept { return std::nullopt; }
bool AnnualAbonement::is_valid(DateTime start) const noexcept { return this->is_active(start); }
void AnnualAbonement::register_visit() noexcept {}
void AnnualAbonement::cancel_visit() noexcept {}
std::unique_ptr<Abonement> AnnualAbonement::clone() const {
    return std::make_unique<AnnualAbonement>(*this);
}
