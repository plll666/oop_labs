#include "selection.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

Selection::Selection() noexcept
    : data_(nullptr),
      size_(0),
      capacity_(0) {}

Selection::Selection(const Selection& other)
    : data_(nullptr),
      size_(other.size_),
      capacity_(other.capacity_) {
    if (capacity_ != 0) {
        data_ = std::make_unique<std::weak_ptr<const Product>[]>(capacity_);

        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
}

Selection::Selection(Selection&& other) noexcept
    : data_(std::move(other.data_)),
      size_(other.size_),
      capacity_(other.capacity_) {
    other.size_ = 0;
    other.capacity_ = 0;
}

Selection& Selection::operator=(const Selection& other) {
    if (this != &other) {
        Selection temp(other);
        *this = std::move(temp);
    }

    return *this;
}

Selection& Selection::operator=(Selection&& other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.size_ = 0;
        other.capacity_ = 0;
    }

    return *this;
}

Selection::~Selection() = default;

std::size_t Selection::size() const noexcept {
    return size_;
}

std::size_t Selection::capacity() const noexcept {
    return capacity_;
}

bool Selection::empty() const noexcept {
    return size_ == 0;
}

void Selection::push_back(std::weak_ptr<const Product> product) {
    if (size_ == capacity_) {
        grow();
    }

    data_[size_] = std::move(product);
    ++size_;
}

std::weak_ptr<const Product> Selection::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("selection index is out of range");
    }

    return data_[index];
}

void Selection::grow() {
    if (capacity_ > std::numeric_limits<std::size_t>::max() / 2) {
        throw std::length_error("selection is too large");
    }

    const std::size_t newCapacity = capacity_ == 0 ? 1 : capacity_ * 2;

    auto newData =
        std::make_unique<std::weak_ptr<const Product>[]>(newCapacity);

    for (std::size_t i = 0; i < size_; ++i) {
        newData[i] = data_[i];
    }

    data_ = std::move(newData);
    capacity_ = newCapacity;
}
