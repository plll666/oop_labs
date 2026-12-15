#include "celestial_body.hpp"

#include <cmath>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>

CelestialBody::operator double() const {
    return metric();
}

bool CelestialBody::operator==(const CelestialBody& other) const {
    return std::abs(metric() - other.metric()) < kEps;
}

Star::Star(double mass, double radius, double temperature)
    : Mass(mass), Radius(radius), Temperature(temperature) {
    if (Mass <= 0 || Radius <= 0 || Temperature < 0) {
        throw std::invalid_argument(
            "Star: mass and radius must be positive, temperature non-negative");
    }
}

CelestialBody* Star::clone() const {
    return new Star(*this);
}

double Star::metric() const {
    return Mass * kG / (Radius * Radius);
}

std::ostream& Star::print(std::ostream& os) const {
    os << "Star: M=" << Mass << " R=" << Radius
       << " T=" << Temperature << " metric=" << metric();
    return os;
}

std::istream& Star::read(std::istream& in) {
    double mass, radius, temperature;
    if (in >> mass >> radius >> temperature) {
        if (mass > 0 && radius > 0 && temperature >= 0) {
            Mass = mass;
            Radius = radius;
            Temperature = temperature;
        } else {
            in.setstate(std::ios::failbit);
        }
    }
    return in;
}

std::string Star::stellarClass() const {
    if (Temperature >= 30000) {
        return "O";
    } else if (Temperature >= 10000) {
        return "B";
    } else if (Temperature >= 7500) {
        return "A";
    } else if (Temperature >= 6000) {
        return "F";
    } else if (Temperature >= 5200) {
        return "G";
    } else if (Temperature >= 3700) {
        return "K";
    }
    return "M";
}

Planet::Planet(double mass, double radius, double temperature)
    : Mass(mass), Radius(radius), Temperature(temperature) {
    if (Mass <= 0 || Radius <= 0 || Temperature < 0) {
        throw std::invalid_argument(
            "Planet: mass and radius must be positive, temperature non-negative");
    }
}

CelestialBody* Planet::clone() const {
    return new Planet(*this);
}

double Planet::metric() const {
    return Mass * kG / (Radius * Radius);
}

std::ostream& Planet::print(std::ostream& os) const {
    os << "Planet: M=" << Mass << " R=" << Radius
       << " T=" << Temperature << " metric=" << metric();
    return os;
}

std::istream& Planet::read(std::istream& in) {
    double mass, radius, temperature;
    if (in >> mass >> radius >> temperature) {
        if (mass > 0 && radius > 0 && temperature >= 0) {
            Mass = mass;
            Radius = radius;
            Temperature = temperature;
        } else {
            in.setstate(std::ios::failbit);
        }
    }
    return in;
}

bool Planet::isHabitable() const {
    return std::abs(Temperature - 290.0) < 60.0 && metric() >= 5.0
        && metric() <= 15.0;
}

Moon::Moon(double mass, double radius, double orbitalPeriod,
           double rotationPeriod)
    : Mass(mass), Radius(radius), T_orbit(orbitalPeriod),
      T_rot(rotationPeriod) {
    if (Mass <= 0 || Radius <= 0 || T_orbit <= 0 || T_rot <= 0) {
        throw std::invalid_argument(
            "Moon: mass, radius and both periods must be positive");
    }
}

CelestialBody* Moon::clone() const {
    return new Moon(*this);
}

double Moon::metric() const {
    return Mass * kG / (Radius * Radius);
}

std::ostream& Moon::print(std::ostream& os) const {
    os << "Moon: M=" << Mass << " R=" << Radius
       << " T_orbit=" << T_orbit << " T_rot=" << T_rot
       << " metric=" << metric();
    return os;
}

std::istream& Moon::read(std::istream& in) {
    double mass, radius, orbitalPeriod, rotationPeriod;
    if (in >> mass >> radius >> orbitalPeriod >> rotationPeriod) {
        if (mass > 0 && radius > 0 && orbitalPeriod > 0
            && rotationPeriod > 0) {
            Mass = mass;
            Radius = radius;
            T_orbit = orbitalPeriod;
            T_rot = rotationPeriod;
        } else {
            in.setstate(std::ios::failbit);
        }
    }
    return in;
}

bool Moon::tidallyLocked() const {
    return std::abs(T_orbit - T_rot) < kEps * T_orbit;
}

std::ostream& operator<<(std::ostream& os, const CelestialBody& body) {
    return body.print(os);
}

std::istream& operator>>(std::istream& in, CelestialBody& body) {
    return body.read(in);
}
