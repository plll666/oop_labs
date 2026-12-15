#include "criterion.hpp"

#include <cmath>
#include <stdexcept>

PriceCriterion::PriceCriterion(double threshold)
    : threshold_(threshold) {
    if (!std::isfinite(threshold_)) {
        throw std::invalid_argument("price threshold must be finite");
    }
}

bool PriceCriterion::matches(const Product& product) const {
    return product.getPrice() < threshold_;
}

bool AllCriterion::matches(const Product&) const {
    return true;
}
