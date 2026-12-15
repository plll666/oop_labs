#include "collection.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

CelestialCollection::CelestialCollection()
    : data(new CelestialBody*[4]), size(0), capacity(4) {}

CelestialCollection::~CelestialCollection() {
    clear();
    delete[] data;
}

CelestialCollection::CelestialCollection(const CelestialCollection& other)
    : data(other.capacity ? new CelestialBody*[other.capacity] : nullptr),
      size(0), capacity(other.capacity) {
    try {
        for (; size < other.size; ++size)
            data[size] = other.data[size]->clone();
    } catch (...) {
        clear();
        delete[] data;
        throw;
    }
}

CelestialCollection& CelestialCollection::operator=(
    const CelestialCollection& other) {
    if (this != &other) {
        CelestialCollection copy(other);
        swap(copy);
    }
    return *this;
}

CelestialCollection::CelestialCollection(CelestialCollection&& other) noexcept
    : data(other.data), size(other.size), capacity(other.capacity) {
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
}

CelestialCollection& CelestialCollection::operator=(
    CelestialCollection&& other) noexcept {
    if (this != &other) {
        clear();
        delete[] data;
        data = other.data;
        size = other.size;
        capacity = other.capacity;
        other.data = nullptr;
        other.size = 0;
        other.capacity = 0;
    }
    return *this;
}

void CelestialCollection::add(CelestialBody* body) {
    if (!body)
        throw std::invalid_argument("Cannot add a null pointer.");
    for (std::size_t i = 0; i < size; ++i)
        if (data[i] == body)
            throw std::invalid_argument("Object already exists.");

    if (size == capacity) {
        if (capacity > std::numeric_limits<std::size_t>::max() / 2)
            throw std::length_error("Collection is too large.");
        std::size_t newCapacity = capacity == 0 ? 4 : capacity * 2;
        CelestialBody** newData = new CelestialBody*[newCapacity];
        for (std::size_t i = 0; i < size; ++i)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }
    data[size++] = body;
}

std::size_t CelestialCollection::getSize() const noexcept {
    return size;
}

CelestialBody& CelestialCollection::at(std::size_t index) {
    if (index >= size)
        throw std::out_of_range("Invalid index.");
    return *data[index];
}

const CelestialBody& CelestialCollection::at(std::size_t index) const {
    if (index >= size)
        throw std::out_of_range("Invalid index.");
    return *data[index];
}

CelestialBody& CelestialCollection::operator[](std::size_t index) {
    return at(index);
}

const CelestialBody& CelestialCollection::operator[](std::size_t index) const {
    return at(index);
}

void CelestialCollection::remove(std::size_t index) {
    if (index >= size)
        throw std::out_of_range("Invalid index.");
    delete data[index];
    for (std::size_t i = index; i + 1 < size; ++i)
        data[i] = data[i + 1];
    data[--size] = nullptr;
}

double CelestialCollection::totalMetric() const {
    double sum = 0;
    for (std::size_t i = 0; i < size; ++i)
        sum += data[i]->metric();
    return sum;
}

CelestialCollection::TypeCounts CelestialCollection::countTypes() const {
    TypeCounts counts;
    for (std::size_t i = 0; i < size; ++i) {
        const CelestialBody* body = data[i];
        if (dynamic_cast<const Star*>(body)) ++counts.stars;
        if (dynamic_cast<const Planet*>(body)) ++counts.planets;
        if (dynamic_cast<const Moon*>(body)) ++counts.moons;
    }
    return counts;
}

void CelestialCollection::clear() noexcept {
    for (std::size_t i = 0; i < size; ++i)
        delete data[i];
    size = 0;
}

void CelestialCollection::swap(CelestialCollection& other) noexcept {
    std::swap(data, other.data);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
}
