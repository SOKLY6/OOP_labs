#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

#include "models/date_time.h"

class Abonement {
    private:
        int id_;
        std::string owner_;
        double price_;
        DateTime registered_;
        DateTime end_;

    protected:
        Abonement(int id, std::string owner, double price, DateTime registered, int days);

    public:
        virtual ~Abonement();
        int GetId() const;
        const std::string& GetOwner() const;
        double GetPrice() const;
        DateTime GetRegistered() const;
        DateTime GetEnd() const;
        bool is_active(DateTime date) const noexcept;
        void edit(std::string owner, double price);
        virtual std::string_view GetType() const noexcept = 0;
        virtual std::optional<std::size_t> GetRemaining() const noexcept = 0;
        virtual bool is_valid(DateTime start) const noexcept = 0;
        virtual void register_visit() noexcept = 0;
        virtual void cancel_visit() noexcept = 0;
        virtual std::unique_ptr<Abonement> clone() const = 0;
};

class MonthlyAbonement final : public Abonement {
    private:
        std::size_t remaining_;

    public:
        MonthlyAbonement(int id, std::string owner, double price, DateTime registered);
        std::string_view GetType() const noexcept override;
        std::optional<std::size_t> GetRemaining() const noexcept override;
        bool is_valid(DateTime start) const noexcept override;
        void register_visit() noexcept override;
        void cancel_visit() noexcept override;
        std::unique_ptr<Abonement> clone() const override;
};

class AnnualAbonement final : public Abonement {
    public:
        AnnualAbonement(int id, std::string owner, double price, DateTime registered);
        std::string_view GetType() const noexcept override;
        std::optional<std::size_t> GetRemaining() const noexcept override;
        bool is_valid(DateTime start) const noexcept override;
        void register_visit() noexcept override;
        void cancel_visit() noexcept override;
        std::unique_ptr<Abonement> clone() const override;
};
