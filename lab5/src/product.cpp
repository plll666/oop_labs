#include "product.hpp"

#include <cmath>
#include <ostream>
#include <stdexcept>
#include <utility>

int Product::alive_ = 0;

Product::Product(std::string name, std::string category, double price)
    : name_(std::move(name)),
      category_(std::move(category)),
      price_(price) {
    if (!std::isfinite(price_) || price_ < 0.0) {
        throw std::invalid_argument("price must be finite and non-negative");
    }

    ++alive_;
}

Product::Product(double price)
    : Product("", "", price) {}

Product::Product(const Product& other)
    : name_(other.name_),
      category_(other.category_),
      price_(other.price_) {
    ++alive_;
}

Product::Product(Product&& other) noexcept
    : name_(std::move(other.name_)),
      category_(std::move(other.category_)),
      price_(other.price_) {
    ++alive_;
}

Product& Product::operator=(const Product& other) {
    if (this != &other) {
        name_ = other.name_;
        category_ = other.category_;
        price_ = other.price_;
    }

    return *this;
}

Product& Product::operator=(Product&& other) noexcept {
    if (this != &other) {
        name_ = std::move(other.name_);
        category_ = std::move(other.category_);
        price_ = other.price_;
    }

    return *this;
}

Product::~Product() {
    --alive_;
}

const std::string& Product::getName() const noexcept {
    return name_;
}

const std::string& Product::getCategory() const noexcept {
    return category_;
}

double Product::getPrice() const noexcept {
    return price_;
}

int Product::getAliveCount() noexcept {
    return alive_;
}

bool Product::operator<(const Product& other) const noexcept {
    return price_ < other.price_;
}

bool Product::operator==(const Product& other) const noexcept {
    return !(price_ < other.price_) && !(other.price_ < price_);
}

std::ostream& operator<<(std::ostream& out, const Product& product) {
    out << product.getName() << ' '
        << product.getCategory() << ' '
        << product.getPrice();

    return out;
}
