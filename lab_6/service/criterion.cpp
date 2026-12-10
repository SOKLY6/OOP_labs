#include "service/criterion.h"

#include <limits>
#include <stdexcept>

AbonementCriterion::~AbonementCriterion() = default;
VisitsCriterion::VisitsCriterion(std::size_t minimum) : minimum_(minimum) {}
bool VisitsCriterion::matches(const Abonement&, std::size_t visits) const {
    return visits >= this->minimum_;
}
PriceCriterion::PriceCriterion(double maximum) : maximum_(maximum) {
    if (not (maximum >= 0.0 and maximum <= std::numeric_limits<double>::max())) {
        throw std::invalid_argument("Предел цены должен быть неотрицательным конечным числом");
    }
}
bool PriceCriterion::matches(const Abonement& abonement, std::size_t) const {
    return abonement.GetPrice() <= this->maximum_;
}
ActiveCriterion::ActiveCriterion(DateTime date) : date_(date) { validate_date(date); }
bool ActiveCriterion::matches(const Abonement& abonement, std::size_t) const {
    return abonement.is_active(this->date_);
}
