#pragma once

#include "service/factory.h"

class QuarterlyAbonement final : public Abonement {
    private:
        std::size_t remaining_;

    public:
        QuarterlyAbonement(int id, std::string owner, double price, DateTime registered);
        std::string_view GetType() const noexcept override;
        std::optional<std::size_t> GetRemaining() const noexcept override;
        bool is_valid(DateTime start) const noexcept override;
        void register_visit() noexcept override;
        void cancel_visit() noexcept override;
        std::unique_ptr<Abonement> clone() const override;
};

class QuarterlyFactory final : public AbonementFactory {
    public:
        std::string_view name() const override;
        std::unique_ptr<Abonement> create(int id, std::string owner, double price,
                                         DateTime registered) const override;
};
