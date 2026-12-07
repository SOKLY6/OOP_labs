#pragma once

#include <iostream>

#define EPS 1e-12L

class GeoCoordinate {
    private:
        long double latitude_;
        long double longitude_;
    public:
        GeoCoordinate();
        GeoCoordinate(const long double latitude, const long double longitude);

        long double GetLatitude() const;
        long double GetLongitude() const;
        
        bool operator==(const GeoCoordinate& other) const;
        bool operator<(const GeoCoordinate& other) const;
        bool operator<=(const GeoCoordinate& other) const;
        friend std::ostream& operator<<(std::ostream& out, const GeoCoordinate& coordinate);
};
