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
    void update() override;

    void handleKeyPressed(const sf::Event::KeyPressed& keyPressed);
    void handleKeyReleased(const sf::Event::KeyReleased& keyReleased);
    
private:
    std::array<bool, 4> m_inputs;
    const Level& m_level;
};
