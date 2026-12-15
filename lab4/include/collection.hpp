#pragma once

#include "celestial_body.hpp"

#include <cstddef>

class CelestialCollection {
public:
    CelestialCollection();
    ~CelestialCollection();

    CelestialCollection(const CelestialCollection& other);
    CelestialCollection& operator=(const CelestialCollection& other);
    CelestialCollection(CelestialCollection&& other) noexcept;
    CelestialCollection& operator=(CelestialCollection&& other) noexcept;

    void add(CelestialBody* body);

    std::size_t getSize() const noexcept;

    CelestialBody& at(std::size_t index);
    const CelestialBody& at(std::size_t index) const;
    CelestialBody& operator[](std::size_t index);
    const CelestialBody& operator[](std::size_t index) const;

    void remove(std::size_t index);

    double totalMetric() const;

    struct TypeCounts {
        std::size_t stars = 0;
        std::size_t planets = 0;
        std::size_t moons = 0;
    };
    TypeCounts countTypes() const;

private:
    void clear() noexcept;
    void swap(CelestialCollection& other) noexcept;

    CelestialBody** data = nullptr;
    std::size_t size = 0;
    std::size_t capacity = 0;
};
