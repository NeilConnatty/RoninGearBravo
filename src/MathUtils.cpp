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
    sf::Angle angle = sf::radians(std::atan2f(dy, dx));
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

    CHECK_FALSE(isPointInCone({3.f, 3.f}, centre, radius, 0.f, 90.f));
    CHECK_FALSE(isPointInCone({1.f, 1.f}, centre, radius, 90.f, 180.f));
    CHECK_FALSE(isPointInCone({-1.f, 1.f}, centre, radius, 0.f, 90.f));
    CHECK_FALSE(isPointInCone({1.f, 0.1f}, centre, radius, 0.f, 0.f));

    CHECK(isPointInCone({1.f, 0.f}, centre, radius, 0.f, 0.f));
    CHECK(isPointInCone({1.f, 1.f}, centre, radius, 0.f, 90.f));
    CHECK(isPointInCone({0.5f, 0.5f}, centre, radius, 316.f, 45.f));

}

}