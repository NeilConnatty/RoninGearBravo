#include <SFML/Graphics.hpp> 

class Level;
class Tilesets;

class Player
{
public:
    Player(const Level& level) : m_level(level) {}

    void initialize(const ldtk::EntityRef& playerData, const Tilesets& tilesets);
    void update();
    void draw(sf::RenderTarget& target) const;
    sf::Vector2f getPosition() const { return m_transform.transformPoint(m_centre); }

    void handleKeyPressed(const sf::Event::KeyPressed& keyPressed);
    void handleKeyReleased(const sf::Event::KeyReleased& keyReleased);
    
    sf::FloatRect getCollider() const;
    void resolveCollision(sf::FloatRect intersection);
    
private:
    sf::Transform m_transform;
    std::array<bool, 4> m_inputs;
    sf::Texture m_texture;
    sf::FloatRect m_collider{{0.f, 16.f}, {16.f, 16.f}};
    sf::Vector2f m_centre{8.f, 16.f};
    float m_speed{0.f};
    const Level& m_level;

    enum PlayerFacing {
        FACING_UP = 0,
        FACING_LEFT,
        FACING_DOWN,
        FACING_RIGHT,
    };
    PlayerFacing m_facing = FACING_DOWN;
    std::array<sf::IntRect, 4> m_textureRects;
};
