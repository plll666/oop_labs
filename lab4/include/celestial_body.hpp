#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>

class CelestialBody {
public:
    static constexpr double kEps = 1e-6;
    static constexpr double kG = 6.674e-11;

    CelestialBody() noexcept { ++s_alive; }
    CelestialBody(const CelestialBody&) noexcept { ++s_alive; }
    CelestialBody& operator=(const CelestialBody&) noexcept = default;
    virtual ~CelestialBody() { --s_alive; }

    virtual double metric() const = 0;
    virtual std::ostream& print(std::ostream& os) const = 0;
    virtual std::istream& read(std::istream& in) = 0;
    virtual CelestialBody* clone() const = 0;

    explicit operator double() const;
    bool operator==(const CelestialBody& other) const;

    static std::size_t aliveCount() noexcept { return s_alive; }

private:
    static inline std::size_t s_alive = 0;
};

class Star : public CelestialBody {
public:
    Star() = default;
    Star(double mass, double radius, double temperature);

    CelestialBody* clone() const override;
    double metric() const override;
    std::ostream& print(std::ostream& os) const override;
    std::istream& read(std::istream& in) override;

    std::string stellarClass() const;

    double mass() const noexcept { return Mass; }
    double radius() const noexcept { return Radius; }
    double temperature() const noexcept { return Temperature; }

private:
    double Mass = 1.0;
    double Radius = 1.0;
    double Temperature = 0.0;
};

class Planet : public CelestialBody {
public:
    Planet() = default;
    Planet(double mass, double radius, double temperature);

    CelestialBody* clone() const override;
    double metric() const override;
    std::ostream& print(std::ostream& os) const override;
    std::istream& read(std::istream& in) override;

    bool isHabitable() const;

    double mass() const noexcept { return Mass; }
    double radius() const noexcept { return Radius; }
    double temperature() const noexcept { return Temperature; }

private:
    double Mass = 1.0;
    double Radius = 1.0;
    double Temperature = 0.0;
};

class Moon : public CelestialBody {
public:
    Moon() = default;
    Moon(double mass, double radius, double orbitalPeriod,
         double rotationPeriod);

    CelestialBody* clone() const override;
    double metric() const override;
    std::ostream& print(std::ostream& os) const override;
    std::istream& read(std::istream& in) override;

    bool tidallyLocked() const;

    double mass() const noexcept { return Mass; }
    double radius() const noexcept { return Radius; }
    double orbitalPeriod() const noexcept { return T_orbit; }
    double rotationPeriod() const noexcept { return T_rot; }

private:
    double Mass = 1.0;
    double Radius = 1.0;
    double T_orbit = 1.0;
    double T_rot = 1.0;
};

std::ostream& operator<<(std::ostream& os, const CelestialBody& body);
std::istream& operator>>(std::istream& in, CelestialBody& body);
