#pragma once

#include <iostream>
#include <cstddef>

#include "geo_coordinate.h"

class GeoCoordinateSet {
    private:
        GeoCoordinate *array_;
        std::size_t capacity_;
        std::size_t len_;

        std::size_t binary_search(const GeoCoordinate& coordinate) const;
    public:
        GeoCoordinateSet();
        GeoCoordinateSet(const GeoCoordinate *array, std::size_t len);
        GeoCoordinateSet(const GeoCoordinateSet& other);
        GeoCoordinateSet(GeoCoordinateSet&& other) noexcept;
        ~GeoCoordinateSet();

        std::size_t size() const;
        const GeoCoordinate* GetArray() const;
        const GeoCoordinate* begin() const;
        const GeoCoordinate* end() const;

        GeoCoordinateSet& operator=(const GeoCoordinateSet& other);
        GeoCoordinateSet& operator=(GeoCoordinateSet&& other) noexcept;
        void swap(GeoCoordinateSet& other) noexcept;

        bool add(const GeoCoordinate& coordinate);
        bool remove(const GeoCoordinate& coordinate);
        bool contains(const GeoCoordinate& coordinate) const;
        bool operator()(const GeoCoordinate& coordinate) const;
        bool empty() const;

        GeoCoordinateSet& operator+=(const GeoCoordinate& coordinate);
        GeoCoordinateSet& operator-=(const GeoCoordinate& coordinate);

        GeoCoordinateSet operator|(const GeoCoordinateSet& other) const;
        GeoCoordinateSet operator&(const GeoCoordinateSet& other) const;
        GeoCoordinateSet operator-(const GeoCoordinateSet& other) const;

        bool operator==(const GeoCoordinateSet& other) const;
        bool operator!=(const GeoCoordinateSet& other) const;
        bool operator<=(const GeoCoordinateSet& other) const;
        friend std::ostream& operator<<(std::ostream& out, const GeoCoordinateSet& set);
};
