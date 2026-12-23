#pragma once

#include <iosfwd>
class GeoCoordinate {
public:
    GeoCoordinate() noexcept;
    GeoCoordinate(double latitude, double longitude);

    double latitude() const noexcept { return latitude_; }
    double longitude() const noexcept { return longitude_; }

    bool operator==(const GeoCoordinate& other) const noexcept;
    bool operator!=(const GeoCoordinate& other) const noexcept;
    bool operator<(const GeoCoordinate& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const GeoCoordinate& coord);

private:
    static double normalizeZero(double value) noexcept;

    double latitude_;
    double longitude_;
};
