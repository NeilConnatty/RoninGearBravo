#include <MathUtils.h>

#include <doctest.h>

namespace MathUtils
{

bool isPointInCone(sf::Vector2f point, sf::Vector2f centre, float radius, float startAngle, float endAngle)
{
    return false;
}

TEST_CASE("Test isPointInCone") 
{
    sf::Vector2f centre{0.f, 0.f};
    float radius{2.f};

    CHECK_FALSE(isPointInCone({3.f, 3.f}, centre, radius, 0.f, 90.f));
    CHECK_FALSE(isPointInCone({1.f, 1.f}, centre, radius, 90.f, 180.f));
    CHECK_FALSE(isPointInCone({-1.f, 1.f}, centre, radius, 0.f, 90.f));
    
    CHECK(isPointInCone({1.f, 1.f}, centre, radius, 0.f, 90.f));
}

}