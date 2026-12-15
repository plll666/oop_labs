#include <gtest/gtest.h>

#include "celestial_body.hpp"
#include "collection.hpp"

#include <sstream>
#include <stdexcept>
#include <string>

namespace {

Star makeSun() {
    return Star(1.989e30, 6.957e8, 5778);
}

Planet makeEarth() {
    return Planet(5.972e24, 6.371e6, 288);
}

Moon makeMoon() {
    return Moon(7.342e22, 1.737e6, 2360591, 2360591);
}

}

TEST(Metric, StarKnownValue) {
    const Star sun = makeSun();
    EXPECT_NEAR(sun.metric(), 274.3, 0.5);
}

TEST(Metric, PlanetKnownValue) {
    const Planet earth = makeEarth();
    EXPECT_NEAR(earth.metric(), 9.82, 0.01);
}

TEST(Metric, MoonKnownValue) {
    const Moon moon = makeMoon();
    EXPECT_NEAR(moon.metric(), 1.62, 0.01);
}

TEST(TypeSpecific, StellarClass) {
    EXPECT_EQ(makeSun().stellarClass(), "G");
    EXPECT_EQ(Star(1.0, 1.0, 40000).stellarClass(), "O");
    EXPECT_EQ(Star(1.0, 1.0, 3000).stellarClass(), "M");
}

TEST(TypeSpecific, PlanetIsHabitable) {
    EXPECT_TRUE(makeEarth().isHabitable());
    EXPECT_FALSE(Planet(5.972e24, 6.371e6, 700).isHabitable());
    EXPECT_FALSE(Planet(1.0e30, 1.0e9, 290).isHabitable());
}

TEST(TypeSpecific, MoonTidallyLocked) {
    EXPECT_TRUE(makeMoon().tidallyLocked());
    EXPECT_FALSE(Moon(1.0, 1.0, 100, 50).tidallyLocked());
}

TEST(DynamicCast, CorrectTypeReturnsNonNull) {
    const Star sun = makeSun();
    const Planet earth = makeEarth();
    const Moon moon = makeMoon();

    const CelestialBody& starBody = sun;
    const CelestialBody& earthBody = earth;
    const CelestialBody& moonBody = moon;

    EXPECT_NE(dynamic_cast<const Star*>(&starBody), nullptr);
    EXPECT_NE(dynamic_cast<const Planet*>(&earthBody), nullptr);
    EXPECT_NE(dynamic_cast<const Moon*>(&moonBody), nullptr);
}

TEST(DynamicCast, WrongTypeReturnsNull) {
    const Star sun = makeSun();
    const Planet earth = makeEarth();
    const Moon moon = makeMoon();

    const CelestialBody& starBody = sun;
    const CelestialBody& earthBody = earth;
    const CelestialBody& moonBody = moon;

    EXPECT_EQ(dynamic_cast<const Planet*>(&starBody), nullptr);
    EXPECT_EQ(dynamic_cast<const Moon*>(&starBody), nullptr);
    EXPECT_EQ(dynamic_cast<const Star*>(&earthBody), nullptr);
    EXPECT_EQ(dynamic_cast<const Star*>(&moonBody), nullptr);
}

TEST(Collection, TotalMetricOfSeveralObjects) {
    CelestialCollection collection;
    collection.add(new Star(1.989e30, 6.957e8, 5778));
    collection.add(new Planet(5.972e24, 6.371e6, 288));
    collection.add(new Moon(7.342e22, 1.737e6, 2360591, 2360591));

    const double expected = 274.3 + 9.82 + 1.62;
    EXPECT_NEAR(collection.totalMetric(), expected, 0.5);
    EXPECT_EQ(collection.getSize(), 3u);
}

TEST(Collection, CountTypesViaDynamicCast) {
    CelestialCollection collection;
    collection.add(new Star(1.989e30, 6.957e8, 5778));
    collection.add(new Star(1.0, 1.0, 12000));
    collection.add(new Planet(5.972e24, 6.371e6, 288));
    collection.add(new Moon(7.342e22, 1.737e6, 100, 100));

    const auto counts = collection.countTypes();
    EXPECT_EQ(counts.stars, 2u);
    EXPECT_EQ(counts.planets, 1u);
    EXPECT_EQ(counts.moons, 1u);

    collection.remove(0);
    const auto after = collection.countTypes();
    EXPECT_EQ(after.stars, 1u);
    EXPECT_EQ(after.planets, 1u);
    EXPECT_EQ(after.moons, 1u);
}

TEST(Stream, OutputContainsClassNameAndFields) {
    std::ostringstream os;
    os << makeSun();
    const std::string text = os.str();

    EXPECT_NE(text.find("Star:"), std::string::npos);
    EXPECT_NE(text.find("M="), std::string::npos);
    EXPECT_NE(text.find("R="), std::string::npos);
    EXPECT_NE(text.find("T="), std::string::npos);
    EXPECT_NE(text.find("metric="), std::string::npos);

    std::ostringstream moonOs;
    moonOs << makeMoon();
    EXPECT_NE(moonOs.str().find("Moon:"), std::string::npos);
    EXPECT_NE(moonOs.str().find("T_orbit="), std::string::npos);
}

TEST(Stream, InputGivesExpectedMetric) {
    std::istringstream in("5.972e24 6.371e6 288");
    Planet planet;
    ASSERT_TRUE(static_cast<bool>(in >> planet));
    EXPECT_NEAR(static_cast<double>(planet), 9.82, 0.01);

    std::istringstream moonIn("7.342e22 1.737e6 100 100");
    Moon moon;
    ASSERT_TRUE(static_cast<bool>(moonIn >> moon));
    EXPECT_NEAR(moon.metric(), 1.62, 0.01);
    EXPECT_TRUE(moon.tidallyLocked());
}

TEST(Comparison, EqualityByMetric) {
    const Planet earth1 = makeEarth();
    const Planet earth2(5.972e24, 6.371e6, 288);
    EXPECT_TRUE(earth1 == earth2);

    EXPECT_FALSE(earth1 == makeSun());
    EXPECT_FALSE(makeSun() == makeMoon());
}

TEST(Conversion, OperatorDoubleReturnsMetric) {
    const Star sun = makeSun();
    EXPECT_NEAR(static_cast<double>(sun), sun.metric(), 1e-9);

    const Planet earth = makeEarth();
    EXPECT_NEAR(static_cast<double>(earth), 9.82, 0.01);
}

TEST(Boundary, InvalidSizesThrow) {
    EXPECT_THROW(Star(-1.0, 1.0, 5778), std::invalid_argument);
    EXPECT_THROW(Planet(1.0, 0.0, 288), std::invalid_argument);
    EXPECT_THROW(Moon(1.0, 1.0, -5.0, 1.0), std::invalid_argument);
    EXPECT_NO_THROW(Star(1.0, 1.0, 0.0));
}

TEST(Boundary, InvalidInputSetsFailBit) {
    std::istringstream bad("0 1 1");
    Planet planet;
    EXPECT_FALSE(static_cast<bool>(bad >> planet));

    std::istringstream incomplete("1.0 2.0");
    Star star;
    EXPECT_FALSE(static_cast<bool>(incomplete >> star));
}

TEST(Boundary, EmptyCollection) {
    CelestialCollection collection;
    EXPECT_EQ(collection.getSize(), 0u);
    EXPECT_DOUBLE_EQ(collection.totalMetric(), 0.0);

    const auto counts = collection.countTypes();
    EXPECT_EQ(counts.stars, 0u);
    EXPECT_EQ(counts.planets, 0u);
    EXPECT_EQ(counts.moons, 0u);

    EXPECT_THROW(collection.at(0), std::out_of_range);
    EXPECT_THROW(collection.remove(0), std::out_of_range);
}

TEST(Lifetime, NoLeakAfterDeleteThroughBasePointer) {
    const std::size_t baseline = CelestialBody::aliveCount();

    {
        CelestialCollection collection;
        collection.add(new Star(1.989e30, 6.957e8, 5778));
        collection.add(new Planet(5.972e24, 6.371e6, 288));
        collection.add(new Moon(7.342e22, 1.737e6, 100, 100));
        EXPECT_EQ(CelestialBody::aliveCount(), baseline + 3);

        collection.remove(0);
        EXPECT_EQ(CelestialBody::aliveCount(), baseline + 2);
    }

    EXPECT_EQ(CelestialBody::aliveCount(), baseline);
}

TEST(Lifetime, CopyIsDeepAndSourceKeepsOwnership) {
    const std::size_t baseline = CelestialBody::aliveCount();

    {
        CelestialCollection original;
        original.add(new Planet(5.972e24, 6.371e6, 288));

        CelestialCollection copy(original);
        EXPECT_EQ(copy.getSize(), 1u);
        EXPECT_EQ(CelestialBody::aliveCount(), baseline + 2);

        original.remove(0);
        EXPECT_EQ(original.getSize(), 0u);
        EXPECT_EQ(copy.getSize(), 1u);
        EXPECT_NEAR(copy.totalMetric(), 9.82, 0.01);
    }

    EXPECT_EQ(CelestialBody::aliveCount(), baseline);
}

TEST(Lifetime, MoveLeavesSourceEmpty) {
    const std::size_t baseline = CelestialBody::aliveCount();

    {
        CelestialCollection source;
        source.add(new Star(1.989e30, 6.957e8, 5778));
        source.add(new Moon(7.342e22, 1.737e6, 100, 100));

        CelestialCollection moved(std::move(source));
        EXPECT_EQ(moved.getSize(), 2u);
        EXPECT_EQ(source.getSize(), 0u);
    }

    EXPECT_EQ(CelestialBody::aliveCount(), baseline);
}
