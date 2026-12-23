#include "geo_coordinate.h"

#include <cmath>
#include <ostream>
#include <stdexcept>

double GeoCoordinate::normalizeZero(double value) noexcept {
    return value == 0.0 ? 0.0 : value;
}

GeoCoordinate::GeoCoordinate() noexcept : latitude_(0.0), longitude_(0.0) {}

GeoCoordinate::GeoCoordinate(double latitude, double longitude)
    : latitude_(normalizeZero(latitude)), longitude_(normalizeZero(longitude)) {
    if (!std::isfinite(latitude_) || latitude_ < -90.0 || latitude_ > 90.0) {
        throw std::invalid_argument("GeoCoordinate: latitude must be in [-90, 90]");
    }
    if (!std::isfinite(longitude_) || longitude_ < -180.0 || longitude_ > 180.0) {
        throw std::invalid_argument("GeoCoordinate: longitude must be in [-180, 180]");
    }
}

bool GeoCoordinate::operator==(const GeoCoordinate& other) const noexcept {
    return latitude_ == other.latitude_ && longitude_ == other.longitude_;
}

bool GeoCoordinate::operator!=(const GeoCoordinate& other) const noexcept {
    return !(*this == other);
}

bool GeoCoordinate::operator<(const GeoCoordinate& other) const noexcept {
    if (latitude_ != other.latitude_) {
        return latitude_ < other.latitude_;
    }
    return longitude_ < other.longitude_;
}

std::ostream& operator<<(std::ostream& os, const GeoCoordinate& coord) {
    return os << '(' << coord.latitude_ << ", " << coord.longitude_ << ')';
}
