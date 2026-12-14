#include <SFML/Graphics.hpp> 

class Tilesets;
namespace ldtk
{
class Entity;
}

class Enemy
{
public:
    Enemy() = default;

    void initialize(const ldtk::Entity& enemyData, const Tilesets& tilesets);
    void update();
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
    sf::Vector2f m_centre{8.f, 16.f};
    float m_viewRadius{64.f};
    struct ViewPort {
        float startAngle;
        float endAngle;
    };
    std::array<ViewPort, 4> m_viewPort {
        ViewPort{45.f, 135.f}, ViewPort{135.f, 225.f}, ViewPort{225.f, 315.f}, ViewPort{315.f, 45.f}
    };
};
