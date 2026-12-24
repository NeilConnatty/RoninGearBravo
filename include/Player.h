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
    sf::Angle m_rotation;
    std::array<bool, 4> m_inputs;
    sf::FloatRect m_collider{{8.f, 8.f}, {24.f, 24.f}};
    sf::Vector2f m_centre{16.f, 16.f};
    float m_speed{0.f};
    const Level& m_level;
    sf::Texture m_texture;
    sf::IntRect m_textureRect;
};
