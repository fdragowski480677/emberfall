#pragma once

#include <SFML/Graphics.hpp>

#include <cstdint>
#include <random>
#include <vector>

// A procedurally generated meadow: grass and flowers to walk on, with trees,
// rocks and ponds that block movement. Drawn from one prebuilt vertex array.
// Also keeps a breadth-first "flow field" toward the player that enemies follow.
class TileMap {
public:
    TileMap(int width, int height, float tileSize, unsigned seed);

    bool isSolid(int tx, int ty) const;
    bool collides(const sf::FloatRect& rect) const;
    sf::Vector2f sizePx() const { return {width_ * tileSize_, height_ * tileSize_}; }
    sf::Vector2f center() const { return sizePx() / 2.f; }

    // A tile centre for a new enemy: it can reach the flow target, lies outside `keepOut` (the
    // visible area) and, when possible, is at most maxSteps from the target, so a wave arrives
    // together instead of trickling in from the far corners. Needs updateFlow() first.
    sf::Vector2f spawnPoint(std::mt19937& rng, const sf::FloatRect& keepOut, int maxSteps) const;

    // Rebuilds walking distances to `target` (breadth-first over open tiles).
    void updateFlow(sf::Vector2f target);
    // Walkable steps to the flow target, or -1 if it cannot be reached.
    int flowDistance(int tx, int ty) const;
    // Unit direction along the shortest path to the flow target; zero on its own tile or if unreachable.
    sf::Vector2f flowDirection(sf::Vector2f from) const;

    void render(sf::RenderTarget& target) const;

private:
    enum class Tile : std::uint8_t { Grass, Flowers, Path, Water, Tree, Rock };

    Tile at(int tx, int ty) const { return tiles_[static_cast<std::size_t>(ty * width_ + tx)]; }
    void set(int tx, int ty, Tile t);
    bool inside(int tx, int ty) const { return tx >= 0 && ty >= 0 && tx < width_ && ty < height_; }
    sf::Vector2f tileCenter(int tx, int ty) const { return {(tx + 0.5f) * tileSize_, (ty + 0.5f) * tileSize_}; }

    void generate(std::mt19937& rng);
    void buildVertices(std::mt19937& rng);

    int width_;
    int height_;
    float tileSize_;
    std::vector<Tile> tiles_;
    std::vector<int> flow_;
    int flowTarget_ = -1;
    sf::VertexArray ground_{sf::PrimitiveType::Triangles};
};
