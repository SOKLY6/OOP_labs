#include "route_criterion.h"

#include <limits>
#include <stdexcept>

RouteCriterion::~RouteCriterion() = default;

LengthCriterion::LengthCriterion(double limit) : limit_(limit) {
    if (!(0.0 <= limit && limit <= std::numeric_limits<double>::max())) {
        throw std::invalid_argument("Порог должен быть неотрицательным конечным числом");
    }
}

bool LengthCriterion::matches(const Route& route) const {
    return route.GetLength() < this->limit_;
}

bool AllRoutesCriterion::matches(const Route&) const {
    return true;
}
