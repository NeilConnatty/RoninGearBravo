
#include <LDtkLoader/Entity.hpp>

#include <Entity.h>
#include <Level.h>
#include <Tilesets.h>

void Entity::initialize(const ldtk::Entity& entityData, const Tilesets& tilesets)
{
    m_speed = entityData.getField<float>("Speed").value();

    m_transform = sf::Transform::Identity;
    ldtk::IntPoint worldPos = entityData.getWorldPosition();
    m_transform.translate({static_cast<float>(worldPos.x), static_cast<float>(worldPos.y)});

    auto tileData = entityData.getField<ldtk::TileRect>("IdleSprite").value();
    ldtk::IntPoint texSize = entityData.getSize();
    m_texture = tilesets.getTexture(tileData.getTileset().uid); 
    m_textureRect = sf::IntRect{{0, 0}, {texSize.x, texSize.y}};
}

void Entity::draw(sf::RenderTarget& target) const
{
    sf::Transform tempTransform = m_transform;
    tempTransform.rotate(m_rotation, m_centre);
    target.draw(sf::Sprite{m_texture, m_textureRect}, tempTransform);

#ifdef RENDER_COLLIDERS
    sf::RectangleShape rec;
    rec.setSize(m_collider.size);
    rec.setPosition(m_collider.position);
    rec.setFillColor(sf::Color::Transparent);
    rec.setOutlineThickness(-1.f);
    rec.setOutlineColor(sf::Color::Yellow);
    target.draw(rec, tempTransform);
#endif
}