#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>

class Route final {
    private:
        std::string name_;
        double length_;
        double time_;
        static std::size_t alive_count_;

    public:
        Route();
        explicit Route(double length);
        Route(std::string name, double length, double time);
        Route(const Route& other);
        Route(Route&& other) noexcept;
        ~Route();

        Route& operator=(const Route& other);
        Route& operator=(Route&& other) noexcept;
        void swap(Route& other) noexcept;

        const std::string& GetName() const;
        double GetLength() const;
        double GetTime() const;
        static std::size_t GetAliveCount();

        bool operator<(const Route& other) const;
        bool operator==(const Route& other) const;
};

std::ostream& operator<<(std::ostream& out, const Route& route);
