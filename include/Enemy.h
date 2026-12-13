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
};
