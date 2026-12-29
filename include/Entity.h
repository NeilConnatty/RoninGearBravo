#pragma once

#include <SFML/Graphics.hpp>

namespace ldtk
{
class Entity;
}

class Tilesets;

class Entity
{
public:
    Entity() = default;
    virtual ~Entity() = default;

    virtual void initialize(const ldtk::Entity& entityData, const Tilesets& tilesets);
    virtual void update(sf::Time dt) = 0;
    virtual void draw(sf::RenderTarget& target) const;

    inline sf::Vector2f getPosition() const { return m_transform.transformPoint(m_centre); }
    inline sf::FloatRect getBoundingBox() const { return m_transform.transformRect(m_collider); }

protected:
    sf::Transform m_transform;
    sf::Angle m_rotation;

    sf::FloatRect m_collider{{8.f, 8.f}, {16.f, 16.f}};
    sf::Vector2f m_centre{16.f, 16.f};
    float m_speed{0.f};

private:
    sf::Texture m_texture;
    sf::IntRect m_textureRect;
};