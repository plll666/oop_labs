#include "collection.hpp"

#include <iostream>
#include <memory>
#include <utility>

int main() {
    try {
        CelestialCollection collection;

        auto star = std::make_unique<Star>(
            1.989e30, 6.957e8, 5778
        );

        auto planet = std::make_unique<Planet>(
            5.972e24, 6.371e6, 288
        );

        auto moon = std::make_unique<Moon>(
            7.342e22, 1.737e6, 2360591, 2360591
        );

        collection.add(star.get());
        star.release();

        collection.add(planet.get());
        planet.release();

        collection.add(moon.get());
        moon.release();

        std::cout << "Celestial bodies:\n";

        for (std::size_t i = 0; i < collection.getSize(); ++i) {
            std::cout << collection[i] << '\n';
        }

        std::cout << "\nCollection size: "
                  << collection.getSize() << '\n';

        std::cout << "Total metric: "
                  << collection.totalMetric() << " m/s^2\n";

        std::cout << "\nSpecific methods (via dynamic_cast):\n";
        std::cout << std::boolalpha;

        for (std::size_t i = 0; i < collection.getSize(); ++i) {
            const CelestialBody& body = collection[i];

            if (const Star* s = dynamic_cast<const Star*>(&body)) {
                std::cout << "Stellar class: "
                          << s->stellarClass() << '\n';
            }

            if (const Planet* p = dynamic_cast<const Planet*>(&body)) {
                std::cout << "Is habitable: "
                          << p->isHabitable() << '\n';
            }

            if (const Moon* m = dynamic_cast<const Moon*>(&body)) {
                std::cout << "Tidally locked: "
                          << m->tidallyLocked() << '\n';
            }
        }

        auto counts = collection.countTypes();

        std::cout << "\nType counts (variant 18):\n";
        std::cout << "Stars: " << counts.stars << '\n';
        std::cout << "Planets: " << counts.planets << '\n';
        std::cout << "Moons: " << counts.moons << '\n';

        double g = static_cast<double>(collection[1]);

        std::cout << "\nPlanet metric: " << g << '\n';

        std::cout << "Star == Planet: "
                  << (collection[0] == collection[1]) << '\n';

        Planet inputPlanet;

        std::cout << "\nEnter planet mass, radius and temperature:\n";

        if (std::cin >> inputPlanet) {
            std::cout << inputPlanet << '\n';
        } else {
            std::cout << "Invalid input.\n";
        }

        CelestialCollection copied(collection);

        CelestialCollection assigned;
        assigned = collection;

        CelestialCollection moved(std::move(copied));

        CelestialCollection moveAssigned;
        moveAssigned = std::move(assigned);

        collection.remove(0);

        std::cout << "\nOriginal size after removal: "
                  << collection.getSize() << '\n';

        std::cout << "Moved collection size: "
                  << moved.getSize() << '\n';

        std::cout << "Move-assigned collection size: "
                  << moveAssigned.getSize() << '\n';

        std::cout << "\nAlive bodies: "
                  << CelestialBody::aliveCount() << '\n';

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
