#pragma once

#include <iosfwd>
#include <string>

class Product {
public:
    Product(std::string name, std::string category, double price);

    explicit Product(double price);

    Product(const Product& other);
    Product(Product&& other) noexcept;

    Product& operator=(const Product& other);
    Product& operator=(Product&& other) noexcept;

    ~Product();

    const std::string& getName() const noexcept;
    const std::string& getCategory() const noexcept;
    double getPrice() const noexcept;

    static int getAliveCount() noexcept;

    bool operator<(const Product& other) const noexcept;
    bool operator==(const Product& other) const noexcept;

private:
    std::string name_;
    std::string category_;
    double price_;

    static int alive_;
};

std::ostream& operator<<(std::ostream& out, const Product& product);
