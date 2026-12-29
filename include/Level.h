
#include <SFML/Graphics.hpp>

#include <Enemy.h>

#ifndef RENDER_COLLIDERS
#define RENDER_COLLIDERS
#endif

namespace ldtk
{
class Level;
class Layer;
}
class Tilesets;
class Player;

class Level
{
public:
    Level() = default;

    void initialize(const ldtk::Level& level, const Tilesets& tilesets);
    void update(sf::Time dt, Player& player);

    enum Layer
    {
        BACKGROUND = 0,
        MIDGROUND = 1,
        FOREGROUND = 2,
        LIGHTING = 3,
        NUM_LAYERS = 4
    };
    void drawLayer(sf::RenderTarget& target, Layer layer) const;
    void drawEntities(sf::RenderTarget& target) const;

    std::optional<sf::FloatRect> checkStaticCollision(sf::FloatRect box) const;
    std::optional<sf::FloatRect> checkEntityCollision(sf::FloatRect box) const;

private:
    struct TileLayer
    {
        sf::VertexArray vertices;
        const sf::Texture* texture;
        void draw(sf::RenderTarget& target) const;
    };
    std::array<TileLayer, NUM_LAYERS> m_tileLayers;
    void populateTileLayer(TileLayer& tileLayer, const ldtk::Layer& layerDef, const Tilesets& tilesets);

    std::vector<sf::FloatRect> m_staticColliders;
    void populateStaticColliders(const ldtk::Layer& colliderLayer);

    std::vector<Enemy> m_enemies;
};