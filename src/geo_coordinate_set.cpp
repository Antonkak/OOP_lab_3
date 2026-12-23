#include "geo_coordinate_set.h"

#include <ostream>
#include <utility>

GeoCoordinateSet::GeoCoordinateSet() noexcept
    : data_(nullptr), size_(0), capacity_(0) {}

GeoCoordinateSet::GeoCoordinateSet(const GeoCoordinateSet& other)
    : data_(nullptr), size_(other.size_), capacity_(other.size_) {
    if (size_ == 0) {
        return;
    }
    data_ = new GeoCoordinate[capacity_];
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

GeoCoordinateSet::GeoCoordinateSet(GeoCoordinateSet&& other) noexcept
    : data_(std::exchange(other.data_, nullptr)),
      size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {}

GeoCoordinateSet& GeoCoordinateSet::operator=(const GeoCoordinateSet& other) {
    if (this != &other) {
        GeoCoordinateSet tmp(other);
        swap(tmp);
    }
    return *this;
}

GeoCoordinateSet& GeoCoordinateSet::operator=(GeoCoordinateSet&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = std::exchange(other.data_, nullptr);
        size_ = std::exchange(other.size_, 0);
        capacity_ = std::exchange(other.capacity_, 0);
    }
    return *this;
}

GeoCoordinateSet::~GeoCoordinateSet() {
    delete[] data_;
    data_ = nullptr;
}

void GeoCoordinateSet::swap(GeoCoordinateSet& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

std::size_t GeoCoordinateSet::lowerBound(const GeoCoordinate& value) const noexcept {
    std::size_t lo = 0;
    std::size_t hi = size_;
    while (lo < hi) {
        const std::size_t mid = lo + (hi - lo) / 2;
        if (data_[mid] < value) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

void GeoCoordinateSet::reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }
    GeoCoordinate* next_data = new GeoCoordinate[new_capacity];
    for (std::size_t i = 0; i < size_; ++i) {
        next_data[i] = data_[i];
    }
    delete[] data_;
    data_ = next_data;
    capacity_ = new_capacity;
}

void GeoCoordinateSet::appendSorted(const GeoCoordinate& value) {
    if (size_ == capacity_) {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_++] = value;
}

bool GeoCoordinateSet::add(const GeoCoordinate& value) {
    const std::size_t pos = lowerBound(value);
    if (pos < size_ && data_[pos] == value) {
        return false;
    }
    if (size_ == capacity_) {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    for (std::size_t i = size_; i > pos; --i) {
        data_[i] = data_[i - 1];
    }
    data_[pos] = value;
    ++size_;
    return true;
}

bool GeoCoordinateSet::remove(const GeoCoordinate& value) {
    const std::size_t pos = lowerBound(value);
    if (pos == size_ || !(data_[pos] == value)) {
        return false;
    }
    for (std::size_t i = pos; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
    return true;
}

bool GeoCoordinateSet::contains(const GeoCoordinate& value) const noexcept {
    const std::size_t pos = lowerBound(value);
    return pos < size_ && data_[pos] == value;
}

bool GeoCoordinateSet::operator()(const GeoCoordinate& value) const noexcept {
    return contains(value);
}

GeoCoordinateSet& GeoCoordinateSet::operator+=(const GeoCoordinate& value) {
    add(value);
    return *this;
}

GeoCoordinateSet& GeoCoordinateSet::operator-=(const GeoCoordinate& value) {
    remove(value);
    return *this;
}

GeoCoordinateSet GeoCoordinateSet::operator|(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    result.reserve(size_ + other.size_);

    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            result.appendSorted(data_[i++]);
        } else if (other.data_[j] < data_[i]) {
            result.appendSorted(other.data_[j++]);
        } else {
            result.appendSorted(data_[i]);
            ++i;
            ++j;
        }
    }
    while (i < size_) {
        result.appendSorted(data_[i++]);
    }
    while (j < other.size_) {
        result.appendSorted(other.data_[j++]);
    }
    return result;
}

GeoCoordinateSet GeoCoordinateSet::operator&(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    const std::size_t min_size = size_ < other.size_ ? size_ : other.size_;
    result.reserve(min_size);

    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            ++i;
        } else if (other.data_[j] < data_[i]) {
            ++j;
        } else {
            result.appendSorted(data_[i]);
            ++i;
            ++j;
        }
    }
    return result;
}

GeoCoordinateSet GeoCoordinateSet::operator-(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    result.reserve(size_);

    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            result.appendSorted(data_[i++]);
        } else if (other.data_[j] < data_[i]) {
            ++j;
        } else {
            ++i;
            ++j;
        }
    }
    while (i < size_) {
        result.appendSorted(data_[i++]);
    }
    return result;
}

bool GeoCoordinateSet::operator==(const GeoCoordinateSet& other) const noexcept {
    if (size_ != other.size_) {
        return false;
    }
    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i] != other.data_[i]) {
            return false;
        }
    }
    return true;
}

bool GeoCoordinateSet::operator!=(const GeoCoordinateSet& other) const noexcept {
    return !(*this == other);
}

bool GeoCoordinateSet::operator<=(const GeoCoordinateSet& other) const noexcept {
    if (size_ > other.size_) {
        return false;
    }
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            return false;
        }
        if (other.data_[j] < data_[i]) {
            ++j;
        } else {
            ++i;
            ++j;
        }
    }
    return i == size_;
}

std::ostream& operator<<(std::ostream& os, const GeoCoordinateSet& set) {
    if (set.empty()) {
        return os << "{}";
    }
    os << "{ ";
    for (std::size_t i = 0; i < set.size_; ++i) {
        os << set.data_[i];
        if (i + 1 < set.size_) {
            os << ", ";
        }
    }
    os << " }";
    return os;
}
