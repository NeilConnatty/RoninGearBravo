#include <SFML/Graphics.hpp> 

class Tilesets;
namespace ldtk
{
class Entity;
}
class Player;

class Enemy
{
public:
    Enemy() = default;

    void initialize(const ldtk::Entity& enemyData, const Tilesets& tilesets);
    void update(Player& player);
    void draw(sf::RenderTarget& target) const;
    sf::FloatRect getBoundingBox() const;
    
private:
    sf::Transform m_transform;
    sf::Texture m_texture;
    sf::FloatRect m_collider{{0.f, 16.f}, {16.f, 16.f}};
    float m_speed{0.f};

    enum Facing {
        FACING_UP = 0,
        FACING_LEFT,
        FACING_DOWN,
        FACING_RIGHT,
    };
    Facing m_facing = FACING_DOWN;
    std::array<sf::IntRect, 4> m_textureRects;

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
