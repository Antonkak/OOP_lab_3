#pragma once

#include <cstddef>
#include <iosfwd>
#include "geo_coordinate.h"

class GeoCoordinateSet {
public:
    GeoCoordinateSet() noexcept;
    GeoCoordinateSet(const GeoCoordinateSet& other);
    GeoCoordinateSet(GeoCoordinateSet&& other) noexcept;
    GeoCoordinateSet& operator=(const GeoCoordinateSet& other);
    GeoCoordinateSet& operator=(GeoCoordinateSet&& other) noexcept;
    ~GeoCoordinateSet();

    void swap(GeoCoordinateSet& other) noexcept;

    bool add(const GeoCoordinate& value);
    bool remove(const GeoCoordinate& value);
    bool contains(const GeoCoordinate& value) const noexcept;
    bool operator()(const GeoCoordinate& value) const noexcept;

    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }

    GeoCoordinateSet& operator+=(const GeoCoordinate& value);
    GeoCoordinateSet& operator-=(const GeoCoordinate& value);

    GeoCoordinateSet operator|(const GeoCoordinateSet& other) const;
    GeoCoordinateSet operator&(const GeoCoordinateSet& other) const;
    GeoCoordinateSet operator-(const GeoCoordinateSet& other) const;

    bool operator==(const GeoCoordinateSet& other) const noexcept;
    bool operator!=(const GeoCoordinateSet& other) const noexcept;
    bool operator<=(const GeoCoordinateSet& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const GeoCoordinateSet& set);

private:
    std::size_t lowerBound(const GeoCoordinate& value) const noexcept;
    void reserve(std::size_t new_capacity);
    void appendSorted(const GeoCoordinate& value);

    GeoCoordinate* data_;
    std::size_t size_;
    std::size_t capacity_;
};
