#pragma once

#include <SFML/Graphics.hpp>

#include <cstdint>
#include <random>
#include <vector>

// A procedurally generated meadow: grass and flowers to walk on, with trees,
// rocks and ponds that block movement. Drawn from two prebuilt vertex arrays.
class TileMap {
public:
    TileMap(int width, int height, float tileSize, unsigned seed);

    bool isSolid(int tx, int ty) const;
    bool collides(const sf::FloatRect& rect) const;
    sf::Vector2f sizePx() const { return {width_ * tileSize_, height_ * tileSize_}; }
    sf::Vector2f center() const { return sizePx() / 2.f; }

    // A walkable tile centre at least minDistance from `awayFrom`.
    sf::Vector2f randomOpenPosition(std::mt19937& rng, sf::Vector2f awayFrom, float minDistance) const;

    void render(sf::RenderTarget& target) const;

private:
    enum class Tile : std::uint8_t { Grass, Flowers, Path, Water, Tree, Rock };

    Tile at(int tx, int ty) const { return tiles_[static_cast<std::size_t>(ty * width_ + tx)]; }
    void set(int tx, int ty, Tile t);
    bool inside(int tx, int ty) const { return tx >= 0 && ty >= 0 && tx < width_ && ty < height_; }

    void generate(std::mt19937& rng);
    void buildVertices(std::mt19937& rng);

    int width_;
    int height_;
    float tileSize_;
    std::vector<Tile> tiles_;
    sf::VertexArray ground_{sf::PrimitiveType::Triangles};
};
