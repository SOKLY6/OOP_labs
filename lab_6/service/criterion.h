#pragma once

#include <cstddef>

#include "models/abonement.h"

class AbonementCriterion {
    public:
        virtual ~AbonementCriterion();
        virtual bool matches(const Abonement& abonement, std::size_t visits) const = 0;
};

class VisitsCriterion final : public AbonementCriterion {
    private:
        std::size_t minimum_;

    public:
        explicit VisitsCriterion(std::size_t minimum);
        bool matches(const Abonement& abonement, std::size_t visits) const override;
};

class PriceCriterion final : public AbonementCriterion {
    private:
        double maximum_;

    public:
        explicit PriceCriterion(double maximum);
        bool matches(const Abonement& abonement, std::size_t visits) const override;
};

class ActiveCriterion final : public AbonementCriterion {
    private:
        DateTime date_;

    public:
        explicit ActiveCriterion(DateTime date);
        bool matches(const Abonement& abonement, std::size_t visits) const override;
};
