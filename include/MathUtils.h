#pragma once

#include <SFML/System/Vector2.hpp>

namespace MathUtils
{

// Check if 2d point is inside a cone, as defined by a start and end angle within a circle
// Parameters:
// point: the 2d point in question
// centre: centre of circle
// radius: radius of circle
// startAngle: start angle of cone, in degrees (counter-clockwise)
// endAngle: end angle of cone, in degrees (counter-clockwise)
bool isPointInCone(sf::Vector2f point, sf::Vector2f centre, float radius, float startAngle, float endAngle);

// Get angle of vector relative to origin
sf::Angle getAngleOfVector(sf::Vector2f vec);

}