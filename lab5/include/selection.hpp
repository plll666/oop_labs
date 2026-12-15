#pragma once

#include <cstddef>
#include <memory>

#include "product.hpp"

class Selection {
public:
    Selection() noexcept;

    Selection(const Selection& other);
    Selection(Selection&& other) noexcept;

    Selection& operator=(const Selection& other);
    Selection& operator=(Selection&& other) noexcept;

    ~Selection();

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;

    void push_back(std::weak_ptr<const Product> product);

    std::weak_ptr<const Product> operator[](std::size_t index) const;

private:
    void grow();

    std::unique_ptr<std::weak_ptr<const Product>[]> data_;
    std::size_t size_;
    std::size_t capacity_;
};
