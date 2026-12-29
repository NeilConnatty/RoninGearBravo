#pragma once

#include <SFML/Graphics.hpp> 
#include <Entity.h>

class Level;
class Tilesets;

class Player : public Entity
{
public:
    Player(const Level& level) : m_level(level) {}

    void initialize(const ldtk::Entity& playerData, const Tilesets& tilesets) override;
    void update(sf::Time dt) override;
    void draw(sf::RenderTarget& target) const override;

    void handleKeyPressed(const sf::Event::KeyPressed& keyPressed);
    void handleKeyReleased(const sf::Event::KeyReleased& keyReleased);
    
private:
    enum PlayerInput : size_t
    {
        INPUT_UP = 0,
        INPUT_LEFT,
        INPUT_DOWN,
        INPUT_RIGHT,
        INPUT_AIM,
        INPUT_BLINK,
        INPUT_COUNT
    };

    std::array<bool, INPUT_COUNT> m_inputs;
    const Level& m_level;

    bool m_drawArrow{false};
    sf::Texture m_arrowTexture;
    sf::IntRect m_arrowTextureRect;

    float m_blinkSpeed{0.f}; // in pixels per second
    sf::Time m_blinkDuration;
    sf::Time m_currBlink;

    sf::RectangleShape m_weapon{{16.f, 2.f}};
    sf::Time m_attackDuration{sf::milliseconds(66)};
    sf::Time m_currAttack;
};
