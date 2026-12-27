#include <Enemy.h>
#include <Tilesets.h>
#include <Player.h>
#include <MathUtils.h>

#include <LDtkLoader/Entity.hpp>

void Enemy::initialize(const ldtk::Entity& enemyData, const Tilesets& tilesets)
{
    m_speed = enemyData.getField<float>("Speed").value();

    m_transform = sf::Transform::Identity;
    ldtk::IntPoint worldPos = enemyData.getWorldPosition();
    m_transform.translate({static_cast<float>(worldPos.x), static_cast<float>(worldPos.y)});
    
    auto tileData = enemyData.getField<ldtk::TileRect>("IdleSprite").value();
    m_texture = tilesets.getTexture(tileData.getTileset().uid);

    // set up idle frame for each direction
    ldtk::IntPoint texSize = enemyData.getSize();
    m_texture = tilesets.getTexture(tileData.getTileset().uid); 
    m_textureRect = sf::IntRect{{0, 0}, {texSize.x, texSize.y}};
}

void Enemy::update(Player& player)
{
    switch (m_facing)
    {
    case FACING_UP:
        m_rotation = sf::degrees(0.f);
        break;
    case FACING_DOWN:
        m_rotation = sf::degrees(180.f);
        break;
    case FACING_LEFT:
        m_rotation = sf::degrees(90.f);
        break;
    case FACING_RIGHT:
        m_rotation = sf::degrees(270.f);
        break;
    }

    auto viewPort = m_viewCone.viewPort[m_facing];
    if (MathUtils::isPointInCone(player.getPosition(), m_transform.transformPoint(m_viewCone.centre), m_viewCone.viewRadius, viewPort.startAngle, viewPort.endAngle))
    {
        std::cout << "Enemy can see player" << std::endl;
    }
}

void Enemy::draw(sf::RenderTarget& target) const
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

sf::FloatRect Enemy::getBoundingBox() const
{
    return m_transform.transformRect(m_collider);
}
