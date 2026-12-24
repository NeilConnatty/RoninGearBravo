#include <MathUtils.h>

#include <doctest.h>
#include <cmath>

namespace MathUtils
{

bool isPointInCone(sf::Vector2f point, sf::Vector2f centre, float radius, float startAngle, float endAngle)
{
    // first check distance to see if point is inside circle
    float dx = point.x - centre.x;
    float dy = point.y - centre.y;
    if (dx * dx + dy * dy > radius * radius)
        return false;

    // check angle, normalized to [0, 360)
    sf::Angle angle = getAngleOfVector({dx, dy});
    sf::Angle start = sf::degrees(startAngle);
    sf::Angle end = sf::degrees(endAngle);

    if (start <= end)
        return start <= angle && angle <= end;
    // else we handle wrap around across 360 deg (for example, 316 deg to 45 deg)
    return angle >= start || angle <= end;
}

TEST_CASE("Test isPointInCone") 
{
    sf::Vector2f centre{0.f, 0.f};
    float radius{2.f};

    // clearly inside
    CHECK(isPointInCone({1.f, 1.f}, centre, radius, 0.f, 90.f));
    // outside by distance only
    CHECK_FALSE(isPointInCone({3.f, 3.f}, centre, radius, 0.f, 90.f));
    CHECK_FALSE(isPointInCone({2.f, 2.f}, centre, radius, 0.f, 90.f));
    // outside by angle only
    CHECK_FALSE(isPointInCone({1.f, 1.f}, centre, radius, 90.f, 180.f));
    CHECK_FALSE(isPointInCone({-1.f, 1.f}, centre, radius, 0.f, 90.f));
    // outside by angle and distance
    CHECK_FALSE(isPointInCone({3.f, 3.f}, centre, radius, 90.f, 180.f));

    // cone crosses 360 deg line
    CHECK(isPointInCone({0.5f, 0.5f}, centre, radius, 316.f, 45.f));
    CHECK(isPointInCone({0.5f, 0.5f}, centre, radius, -45.f, 45.f));
    CHECK(isPointInCone({0.5f, 0.5f}, centre, radius, -45.f, 450.f));

    // point on outside edge of circle (i.e. distance == radius)
    CHECK(isPointInCone({0.f, 2.f}, centre, radius, 45.f, 115.f));
    // point angle equals start angle
    CHECK(isPointInCone({1.f, 0.f}, centre, radius, 0.f, 90.f));
    // point angle equals end angle
    CHECK(isPointInCone({0.f, 1.f}, centre, radius, 0.f, 90.f));
    // full circle
    CHECK_FALSE(isPointInCone({3.f, 3.f}, centre, radius, 0.f, 360.f));
    CHECK(isPointInCone({1.f, 1.f}, centre, radius, 0.f, 360.f));
    // zero-radius
    CHECK_FALSE(isPointInCone({1.f, 1.f}, centre, 0.f, 0.f, 90.f));
    CHECK(isPointInCone({0.f, 0.f}, centre, 0.f, 0.f, 90.f));
    
    // "cone" is just a line
    CHECK(isPointInCone({1.f, 0.f}, centre, radius, 0.f, 0.f));
    CHECK_FALSE(isPointInCone({1.f, 0.1f}, centre, radius, 0.f, 0.f));
}

sf::Angle getAngleOfVector(sf::Vector2f vec)
{
    return sf::radians(std::atan2(vec.y, vec.x));
}

}