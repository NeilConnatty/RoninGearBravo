#pragma once

#include <SFML/Graphics.hpp>
#include <Entity.h>

class Tilesets;
namespace ldtk
{
class Entity;
}
class Player;

class Enemy : public Entity
{
public:
    Enemy() = default;
    void update(sf::Time dt) override;
    bool checkPointInView(sf::Vector2f point);
    
private:
    enum Facing {
        FACING_UP = 0,
        FACING_LEFT,
        FACING_DOWN,
        FACING_RIGHT,
    };
    Facing m_facing = FACING_RIGHT;

    // enemy view cones defined as a section of a circle, with centre point, radius, start and end angles
    struct ViewCone
    {
        sf::Vector2f centre{8.f, 16.f};
        float viewRadius{64.f};
        struct ViewPort
        {
            float startAngle;
            float endAngle;
        };
        std::array<ViewPort, 4> viewPort{ // need to mirror along x axis, positive y is down
            /* FACING_UP */ ViewPort{225.f, 315.f},
            /* FACING_LEFT */ ViewPort{135.f, 225.f},
            /* FACING_DOWN */ ViewPort{45.f, 135.f},
            /* FACING_RIGHT */ ViewPort{315.f, 45.f}};
    };
    ViewCone m_viewCone;
};
