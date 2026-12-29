#include <Enemy.h>
#include <MathUtils.h>

void Enemy::update(sf::Time dt)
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
        m_rotation = sf::degrees(270.f);
        break;
    case FACING_RIGHT:
        m_rotation = sf::degrees(90.f);
        break;
    }
}

bool Enemy::checkPointInView(sf::Vector2f point)
{
    auto viewPort = m_viewCone.viewPort[m_facing];
    return MathUtils::isPointInCone(
        point, 
        m_transform.transformPoint(m_viewCone.centre), 
        m_viewCone.viewRadius, 
        viewPort.startAngle, 
        viewPort.endAngle);
}
