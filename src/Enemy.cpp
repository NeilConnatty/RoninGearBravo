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
    m_textureRects[FACING_UP] = {
        {tileData.bounds.x, tileData.bounds.y + (texSize.y * 2)},
        {texSize.x, texSize.y}
    };
    m_textureRects[FACING_LEFT] = {
        {tileData.bounds.x + texSize.x, tileData.bounds.y + texSize.y},
        {-texSize.x, texSize.y}
    };
    m_textureRects[FACING_DOWN] = {
        {tileData.bounds.x, tileData.bounds.y},
        {texSize.x, texSize.y}
    };
    m_textureRects[FACING_RIGHT] = {
        {tileData.bounds.x, tileData.bounds.y + texSize.y},
        {texSize.x, texSize.y}
    };
}

void Enemy::update(Player& player)
{
    auto viewPort = m_viewCone.viewPort[m_facing];
    if (MathUtils::isPointInCone(player.getPosition(), m_transform.transformPoint(m_viewCone.centre), m_viewCone.viewRadius, viewPort.startAngle, viewPort.endAngle))
    {
        std::cout << "Enemy can see player" << std::endl;
    }
}

void Enemy::draw(sf::RenderTarget& target) const
{
    target.draw(sf::Sprite{m_texture, m_textureRects[m_facing]}, m_transform);
}

sf::FloatRect Enemy::getBoundingBox() const
{
    return m_transform.transformRect(m_collider);
}
