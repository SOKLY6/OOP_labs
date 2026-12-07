#include "geo_coordinate.h"

#include <cmath>

GeoCoordinate::GeoCoordinate()
    : latitude_(0.0), longitude_(0.0) {
}

GeoCoordinate::GeoCoordinate(const long double latitude, const long double longitude)
    : latitude_(latitude), longitude_(longitude) {
}

long double GeoCoordinate::GetLatitude() const {
    return this->latitude_;
}

long double GeoCoordinate::GetLongitude() const {
    return this->longitude_;
}

bool GeoCoordinate::operator==(const GeoCoordinate& other) const {
    return std::abs(this->latitude_ - other.latitude_) < EPS
        and std::abs(this->longitude_ - other.longitude_) < EPS;
}

bool GeoCoordinate::operator<(const GeoCoordinate& other) const {
    if (std::abs(this->latitude_ - other.latitude_) < EPS) {
        return this->longitude_ < other.longitude_
            and std::abs(this->longitude_ - other.longitude_) >= EPS;
    }
    return this->latitude_ < other.latitude_;
}

bool GeoCoordinate::operator<=(const GeoCoordinate& other) const {
    return this->operator<(other) or this->operator==(other);
}

std::ostream& operator<<(std::ostream& out, const GeoCoordinate& coordinate) {
    out << '(' << coordinate.latitude_ << ", " << coordinate.longitude_ << ')';
    return out;
}
