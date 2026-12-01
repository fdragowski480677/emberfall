#include "World/TileMap.h"

#include <algorithm>
#include <cmath>

namespace {

void addQuad(sf::VertexArray& va, sf::Vector2f pos, sf::Vector2f size, sf::Color color)
{
    const sf::Vector2f a = pos, b = pos + sf::Vector2f{size.x, 0.f}, c = pos + size,
                       d = pos + sf::Vector2f{0.f, size.y};
    for (const sf::Vector2f& p : {a, b, c, a, c, d})
        va.append(sf::Vertex{p, color});
}

sf::Color jitter(sf::Color c, int amount, std::mt19937& rng)
{
    std::uniform_int_distribution<int> d(-amount, amount);
    const int j = d(rng);
    auto clamp = [](int v) { return static_cast<std::uint8_t>(std::clamp(v, 0, 255)); };
    return {clamp(c.r + j), clamp(c.g + j), clamp(c.b + j)};
}

} // namespace

TileMap::TileMap(int width, int height, float tileSize, unsigned seed)
    : width_(width), height_(height), tileSize_(tileSize),
      tiles_(static_cast<std::size_t>(width * height), Tile::Grass)
{
    std::mt19937 rng(seed);
    generate(rng);
    buildVertices(rng);
}

void TileMap::set(int tx, int ty, Tile t)
{
    if (inside(tx, ty))
        tiles_[static_cast<std::size_t>(ty * width_ + tx)] = t;
}

void TileMap::generate(std::mt19937& rng)
{
    std::uniform_real_distribution<float> unit(0.f, 1.f);
    std::uniform_int_distribution<int> rx(3, width_ - 4), ry(3, height_ - 4);

    for (int y = 0; y < height_; ++y)
        for (int x = 0; x < width_; ++x)
            if (unit(rng) < 0.06f)
                set(x, y, Tile::Flowers);

    // Ponds: filled ellipses with a wobbly edge.
    for (int i = 0; i < 5; ++i) {
        const int cx = rx(rng), cy = ry(rng);
        const float r = 2.f + unit(rng) * 3.f;
        for (int y = cy - 6; y <= cy + 6; ++y)
            for (int x = cx - 7; x <= cx + 7; ++x) {
                const float dx = (x - cx) / (r * 1.3f), dy = (y - cy) / r;
                if (dx * dx + dy * dy < 1.f + (unit(rng) - 0.5f) * 0.4f)
                    set(x, y, Tile::Water);
            }
    }

    // Groves of trees scattered around a centre point.
    std::normal_distribution<float> spread(0.f, 2.2f);
    for (int i = 0; i < 16; ++i) {
        const int cx = rx(rng), cy = ry(rng);
        const int count = 6 + static_cast<int>(unit(rng) * 10);
        for (int k = 0; k < count; ++k)
            set(cx + static_cast<int>(std::lround(spread(rng))), cy + static_cast<int>(std::lround(spread(rng))),
                Tile::Tree);
    }

    for (int y = 0; y < height_; ++y)
        for (int x = 0; x < width_; ++x)
            if (at(x, y) == Tile::Grass && unit(rng) < 0.012f)
                set(x, y, Tile::Rock);

    // Two meandering dirt paths crossing the map guarantee it stays connected.
    int py = height_ / 2;
    for (int x = 0; x < width_; ++x) {
        if (unit(rng) < 0.25f)
            py = std::clamp(py + (unit(rng) < 0.5f ? -1 : 1), 4, height_ - 5);
        set(x, py, Tile::Path);
        set(x, py + 1, Tile::Path);
    }
    int px = width_ / 2;
    for (int y = 0; y < height_; ++y) {
        if (unit(rng) < 0.25f)
            px = std::clamp(px + (unit(rng) < 0.5f ? -1 : 1), 4, width_ - 5);
        set(px, y, Tile::Path);
        set(px + 1, y, Tile::Path);
    }

    // Clear a spawn glade in the middle.
    const int mx = width_ / 2, my = height_ / 2;
    for (int y = my - 4; y <= my + 4; ++y)
        for (int x = mx - 4; x <= mx + 4; ++x)
            if (isSolid(x, y))
                set(x, y, Tile::Grass);

    // A thick forest border closes the arena.
    for (int y = 0; y < height_; ++y)
        for (int x = 0; x < width_; ++x)
            if (x < 2 || y < 2 || x >= width_ - 2 || y >= height_ - 2)
                set(x, y, Tile::Tree);
}

void TileMap::buildVertices(std::mt19937& rng)
{
    std::uniform_real_distribution<float> unit(0.f, 1.f);
    const float ts = tileSize_;
    ground_.clear();

    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            const sf::Vector2f p{x * ts, y * ts};
            const Tile t = at(x, y);
            const sf::Color grass = jitter({74, 128, 62}, 6, rng);

            switch (t) {
            case Tile::Grass:
                addQuad(ground_, p, {ts, ts}, grass);
                if (unit(rng) < 0.5f)
                    addQuad(ground_, p + sf::Vector2f{unit(rng) * (ts - 4), unit(rng) * (ts - 6)}, {2, 5},
                            {96, 152, 78});
                break;
            case Tile::Flowers: {
                addQuad(ground_, p, {ts, ts}, grass);
                const sf::Color petals[] = {{236, 222, 120}, {240, 150, 170}, {200, 210, 250}};
                for (int k = 0; k < 4; ++k)
                    addQuad(ground_, p + sf::Vector2f{3 + unit(rng) * (ts - 9), 3 + unit(rng) * (ts - 9)}, {4, 4},
                            petals[static_cast<int>(unit(rng) * 3) % 3]);
                break;
            }
            case Tile::Path:
                addQuad(ground_, p, {ts, ts}, jitter({150, 118, 80}, 6, rng));
                for (int k = 0; k < 3; ++k)
                    addQuad(ground_, p + sf::Vector2f{unit(rng) * (ts - 3), unit(rng) * (ts - 3)}, {3, 3},
                            {124, 96, 64});
                break;
            case Tile::Water:
                addQuad(ground_, p, {ts, ts}, jitter({52, 96, 160}, 4, rng));
                if (unit(rng) < 0.6f)
                    addQuad(ground_, p + sf::Vector2f{4 + unit(rng) * (ts - 16), 6 + unit(rng) * (ts - 12)}, {10, 2},
                            {120, 170, 220});
                break;
            case Tile::Rock:
                addQuad(ground_, p, {ts, ts}, grass);
                addQuad(ground_, p + sf::Vector2f{5, 10}, {ts - 10, ts - 14}, {58, 58, 66});
                addQuad(ground_, p + sf::Vector2f{6, 9}, {ts - 12, ts - 15}, {128, 128, 138});
                addQuad(ground_, p + sf::Vector2f{9, 11}, {6, 4}, {170, 170, 180});
                break;
            case Tile::Tree:
                addQuad(ground_, p, {ts, ts}, jitter({52, 92, 46}, 4, rng));
                addQuad(ground_, p + sf::Vector2f{ts / 2 - 3, ts - 10}, {6, 9}, {92, 60, 36});
                addQuad(ground_, p + sf::Vector2f{3, 2}, {ts - 6, ts - 11}, {22, 56, 30});
                addQuad(ground_, p + sf::Vector2f{5, 3}, {ts - 10, ts - 14}, jitter({40, 96, 46}, 8, rng));
                addQuad(ground_, p + sf::Vector2f{8, 5}, {8, 5}, {78, 140, 70});
                break;
            }
        }
    }
}

bool TileMap::isSolid(int tx, int ty) const
{
    if (!inside(tx, ty))
        return true;
    const Tile t = at(tx, ty);
    return t == Tile::Water || t == Tile::Tree || t == Tile::Rock;
}

bool TileMap::collides(const sf::FloatRect& rect) const
{
    const int x0 = static_cast<int>(std::floor(rect.position.x / tileSize_));
    const int y0 = static_cast<int>(std::floor(rect.position.y / tileSize_));
    const int x1 = static_cast<int>(std::floor((rect.position.x + rect.size.x - 0.01f) / tileSize_));
    const int y1 = static_cast<int>(std::floor((rect.position.y + rect.size.y - 0.01f) / tileSize_));
    for (int y = y0; y <= y1; ++y)
        for (int x = x0; x <= x1; ++x)
            if (isSolid(x, y))
                return true;
    return false;
}

sf::Vector2f TileMap::randomOpenPosition(std::mt19937& rng, sf::Vector2f awayFrom, float minDistance) const
{
    std::uniform_int_distribution<int> rx(2, width_ - 3), ry(2, height_ - 3);
    for (int attempt = 0; attempt < 500; ++attempt) {
        const int x = rx(rng), y = ry(rng);
        // Require a 3x3 clear patch so big enemies don't spawn wedged into trees.
        bool clear = true;
        for (int dy = -1; dy <= 1 && clear; ++dy)
            for (int dx = -1; dx <= 1 && clear; ++dx)
                clear = !isSolid(x + dx, y + dy);
        const sf::Vector2f p{(x + 0.5f) * tileSize_, (y + 0.5f) * tileSize_};
        if (clear && (p - awayFrom).length() >= minDistance)
            return p;
    }
    return center();
}

void TileMap::render(sf::RenderTarget& target) const { target.draw(ground_); }
