#include <SFML/Graphics.hpp>
#include <LDtkLoader/Entity.hpp>

#include <Player.h>
#include <Level.h>
#include <Tilesets.h>
#include <MathUtils.h>


void Player::initialize(const ldtk::Entity& playerData, const Tilesets& tilesets)
{
    Entity::initialize(playerData, tilesets);
    m_inputs = {false, false, false, false};

    auto tileData = playerData.getField<ldtk::TileRect>("BlinkArrow").value();
    ldtk::IntPoint texSize = playerData.getSize();
    m_arrowTexture = tilesets.getTexture(tileData.getTileset().uid); 
    m_arrowTextureRect = sf::IntRect{{0, 0}, {texSize.x, texSize.y}};

    m_blinkSpeed = playerData.getField<float>("BlinkSpeed").value();
    m_blinkDuration = sf::milliseconds(playerData.getField<int>("BlinkDuration").value());

    m_weapon.setPosition(m_centre);
    m_weapon.setRotation(sf::degrees(-45.f));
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
    else if (keyPressed.scancode == sf::Keyboard::Scancode::LShift)
        m_inputs[INPUT_AIM] = true;
    else if (keyPressed.scancode == sf::Keyboard::Scancode::Space)
        m_inputs[INPUT_BLINK] = true;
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
    else if (keyReleased.scancode == sf::Keyboard::Scancode::LShift)
        m_inputs[INPUT_AIM] = false;
    else if (keyReleased.scancode == sf::Keyboard::Scancode::Space)
        m_inputs[INPUT_BLINK] = false;
}

void Player::update(sf::Time dt)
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

    float speed = 0.f;
    m_drawArrow = false;
    
    if (m_currBlink > sf::Time::Zero)
    {
        m_currBlink -= dt;
        speed = m_blinkSpeed * dt.asSeconds();
    }
    else if (m_currAttack > sf::Time::Zero)
    {
        // weapon animation needs to travel 90 degrees in m_attackDuration seconds
        float degreesPerSecond = 90.f / m_attackDuration.asSeconds();
        sf::Angle rotationChange = sf::degrees(degreesPerSecond * dt.asSeconds());
        sf::Angle currRotation = m_weapon.getRotation();
        if (currRotation > sf::Angle::Zero)
        m_weapon.setRotation(currRotation - rotationChange);
        else
        m_weapon.setRotation(currRotation + rotationChange);
        
        m_currAttack -= dt;
    }
    else if (m_inputs[INPUT_AIM])
    {
        if (m_inputs[INPUT_BLINK] && m_currBlink <= sf::Time::Zero)
        {
            m_currBlink = m_blinkDuration;
            speed = m_blinkSpeed * dt.asSeconds();
            m_inputs[INPUT_BLINK] = false;
        }
        else if (direction != sf::Vector2f{0.f, 0.f})
        {
            m_drawArrow = true;
        }
    }
    else if (m_inputs[INPUT_BLINK] && m_currAttack <= sf::Time::Zero)
    {
        m_currAttack = m_attackDuration;
        m_inputs[INPUT_BLINK] = false;
    }
    else
    {
        speed = m_speed * dt.asSeconds();
    }

    if (direction != sf::Vector2f{0.f, 0.f})
    {
        m_rotation = MathUtils::getAngleOfVector(direction) + sf::degrees(90.f);
        direction = direction.normalized();
    }
    sf::Vector2f velocity = direction * speed;
   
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

void Player::draw(sf::RenderTarget& target) const
{
    sf::Transform tempTransform = m_transform;
    tempTransform.rotate(m_rotation, m_centre);
    target.draw(m_weapon, tempTransform);

    Entity::draw(target);
    
    if (m_drawArrow)
        target.draw(sf::Sprite{m_arrowTexture, m_arrowTextureRect}, tempTransform);
}


