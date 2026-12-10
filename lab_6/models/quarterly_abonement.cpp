#include "models/quarterly_abonement.h"

#include <utility>

QuarterlyAbonement::QuarterlyAbonement(int id, std::string owner, double price, DateTime registered)
    : Abonement(id, std::move(owner), price, registered, 90), remaining_(30) {}

std::string_view QuarterlyAbonement::GetType() const noexcept { return "Квартальный"; }
std::optional<std::size_t> QuarterlyAbonement::GetRemaining() const noexcept { return this->remaining_; }
bool QuarterlyAbonement::is_valid(DateTime start) const noexcept {
    return this->is_active(start) and this->remaining_ > 0;
}
void QuarterlyAbonement::register_visit() noexcept { --this->remaining_; }
void QuarterlyAbonement::cancel_visit() noexcept { ++this->remaining_; }
std::unique_ptr<Abonement> QuarterlyAbonement::clone() const {
    return std::make_unique<QuarterlyAbonement>(*this);
}

std::string_view QuarterlyFactory::name() const { return "Квартальный: 90 дней, 30 посещений (расширение)"; }
std::unique_ptr<Abonement> QuarterlyFactory::create(int id, std::string owner, double price,
                                                  DateTime registered) const {
    return std::make_unique<QuarterlyAbonement>(id, std::move(owner), price, registered);
}
