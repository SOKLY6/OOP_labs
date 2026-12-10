#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "models/abonement.h"
#include "service/criterion.h"

class AbonementFactory {
    public:
        virtual ~AbonementFactory();
        virtual std::string_view name() const = 0;
        virtual std::unique_ptr<Abonement> create(int id, std::string owner, double price,
                                                 DateTime registered) const = 0;
};

class MonthlyFactory final : public AbonementFactory {
    public:
        std::string_view name() const override;
        std::unique_ptr<Abonement> create(int id, std::string owner, double price,
                                         DateTime registered) const override;
};

class AnnualFactory final : public AbonementFactory {
    public:
        std::string_view name() const override;
        std::unique_ptr<Abonement> create(int id, std::string owner, double price,
                                         DateTime registered) const override;
};

class CriterionFactory {
    public:
        virtual ~CriterionFactory();
        virtual std::string_view name() const = 0;
        virtual std::string_view prompt() const = 0;
        virtual std::unique_ptr<AbonementCriterion> create(const std::string& value) const = 0;
};

class VisitsFactory final : public CriterionFactory {
    public:
        std::string_view name() const override;
        std::string_view prompt() const override;
        std::unique_ptr<AbonementCriterion> create(const std::string& value) const override;
};

class PriceFactory final : public CriterionFactory {
    public:
        std::string_view name() const override;
        std::string_view prompt() const override;
        std::unique_ptr<AbonementCriterion> create(const std::string& value) const override;
};

class ActiveFactory final : public CriterionFactory {
    public:
        std::string_view name() const override;
        std::string_view prompt() const override;
        std::unique_ptr<AbonementCriterion> create(const std::string& value) const override;
};

using AbonementFactories = std::vector<std::unique_ptr<AbonementFactory>>;
using CriterionFactories = std::vector<std::unique_ptr<CriterionFactory>>;

int parse_integer(const std::string& text);
double parse_number(const std::string& text);
