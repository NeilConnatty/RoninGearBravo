#include <LDtkLoader/Entity.hpp>

#include <SFML/Graphics.hpp>

#include <Player.h>
#include <Level.h>
#include <Tilesets.h>
#include <MathUtils.h>

enum PlayerInput : size_t
{
    INPUT_UP = 0,
    INPUT_LEFT,
    INPUT_DOWN,
    INPUT_RIGHT,
};

void Player::initialize(const ldtk::Entity& playerData, const Tilesets& tilesets)
{
    Entity::initialize(playerData, tilesets);
    m_inputs = {false, false, false, false};
}

void Player::handleKeyPressed(const sf::Event::KeyPressed& keyPressed)
{
    if (keyPressed.scancode == sf::Keyboard::Scancode::W)
        m_inputs[INPUT_UP] = true;
    else if (keyPressed.scancode == sf::Keyboard::Scancode::A)
        m_inputs[INPUT_LEFT] = true;
    else if (keyPressed.scancode == sf::Keyboard::Scancode::S)
        m_inputs[INPUT_DOWN] = true;
    else if (keyPressed.scancode == sf::Keyboard::Scancode::D)
        m_inputs[INPUT_RIGHT] = true;
}

void Player::handleKeyReleased(const sf::Event::KeyReleased& keyReleased)
{
    if (keyReleased.scancode == sf::Keyboard::Scancode::W)
        m_inputs[INPUT_UP] = false;
    else if (keyReleased.scancode == sf::Keyboard::Scancode::A)
        m_inputs[INPUT_LEFT] = false;
    else if (keyReleased.scancode == sf::Keyboard::Scancode::S)
        m_inputs[INPUT_DOWN] = false;
    else if (keyReleased.scancode == sf::Keyboard::Scancode::D)
        m_inputs[INPUT_RIGHT] = false;
}

void Player::update()
{
    sf::Vector2f direction{0.f, 0.f};
    if (m_inputs[INPUT_LEFT])
    {
        direction.x -= 1;
    }
    if (m_inputs[INPUT_RIGHT])
    {
        direction.x += 1;
    }
    if (m_inputs[INPUT_DOWN])
    {
        direction.y += 1;
    }
    if (m_inputs[INPUT_UP])
    {
        direction.y -= 1;
    }

    if (direction == sf::Vector2f{0.f, 0.f})
        return;

    m_rotation = MathUtils::getAngleOfVector(direction) + sf::degrees(90.f);

    direction = direction.normalized();
    sf::Vector2f velocity = direction * m_speed;
   
    //-----------------------------------------------------
    // resolve collisions in y axis
    m_transform.translate({0.f, velocity.y});
    sf::FloatRect nextCollider = m_transform.transformRect(m_collider);
    
    if (auto ret = m_level.checkStaticCollision(nextCollider))
    {
        sf::FloatRect intersect = *ret;
        if (nextCollider.position.y < intersect.position.y)
            m_transform.translate({0.f, -intersect.size.y});
        else
            m_transform.translate({0.f, intersect.size.y});
    }

    if (auto ret = m_level.checkEntityCollision(nextCollider))
    {
        sf::FloatRect intersect = *ret;
        if (nextCollider.position.y < intersect.position.y)
            m_transform.translate({0.f, -intersect.size.y});
        else
            m_transform.translate({0.f, intersect.size.y});
    }

    //-----------------------------------------------------
    // resolve collisions in x axis
    m_transform.translate({velocity.x, 0.f});
    nextCollider = m_transform.transformRect(m_collider);

    if (auto ret = m_level.checkStaticCollision(nextCollider))
    {
        sf::FloatRect intersect = *ret;
        if (nextCollider.position.x < intersect.position.x)
            m_transform.translate({-intersect.size.x, 0.f});
        else
            m_transform.translate({intersect.size.x, 0.f});
    }

    if (auto ret = m_level.checkEntityCollision(nextCollider))
    {
        sf::FloatRect intersect = *ret;
        if (nextCollider.position.x < intersect.position.x)
            m_transform.translate({-intersect.size.x, 0.f});
        else
            m_transform.translate({intersect.size.x, 0.f});
    }
}


