#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>

#include "route.h"

class RouteSelection final {
    private:
        std::unique_ptr<std::weak_ptr<const Route>[]> array_;
        std::size_t size_;
        std::size_t capacity_;

    public:
        RouteSelection();
        RouteSelection(const RouteSelection& other);
        RouteSelection(RouteSelection&& other) noexcept;
        ~RouteSelection();

        RouteSelection& operator=(const RouteSelection& other);
        RouteSelection& operator=(RouteSelection&& other) noexcept;
        void swap(RouteSelection& other) noexcept;

        std::size_t size() const;
        std::size_t capacity() const;
        bool empty() const;
        std::weak_ptr<const Route> at(std::size_t index) const;
        void add(std::weak_ptr<const Route> route);
};

std::ostream& operator<<(std::ostream& out, const RouteSelection& selection);
