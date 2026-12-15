#pragma once

#include "product.hpp"

class Criterion {
public:
    virtual ~Criterion() = default;
    virtual bool matches(const Product& product) const = 0;
};

class PriceCriterion final : public Criterion {
public:
    explicit PriceCriterion(double threshold);

    bool matches(const Product& product) const override;

private:
    double threshold_;
};

class AllCriterion final : public Criterion {
public:
    bool matches(const Product& product) const override;
};
