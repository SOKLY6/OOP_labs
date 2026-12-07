#pragma once

#include "route.h"

class RouteCriterion {
    public:
        virtual ~RouteCriterion();
        virtual bool matches(const Route& route) const = 0;
};

class LengthCriterion : public RouteCriterion {
    private:
        double limit_;

    public:
        explicit LengthCriterion(double limit);
        bool matches(const Route& route) const override;
};

class AllRoutesCriterion : public RouteCriterion {
    public:
        bool matches(const Route& route) const override;
};
