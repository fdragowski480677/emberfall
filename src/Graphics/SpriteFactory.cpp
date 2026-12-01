#include "Graphics/SpriteFactory.h"

#include <array>

namespace {

void rect(sf::Image& img, int x, int y, int w, int h, sf::Color c)
{
    const sf::Vector2u size = img.getSize();
    for (int j = y; j < y + h; ++j)
        for (int i = x; i < x + w; ++i)
            if (i >= 0 && j >= 0 && i < static_cast<int>(size.x) && j < static_cast<int>(size.y))
                img.setPixel({static_cast<unsigned>(i), static_cast<unsigned>(j)}, c);
}

// Gives every opaque shape a 1px dark outline, the classic pixel-art look.
void outline(sf::Image& img, sf::Color c)
{
    const sf::Image src = img;
    const sf::Vector2u size = img.getSize();
    auto opaque = [&](int x, int y) {
        return x >= 0 && y >= 0 && x < static_cast<int>(size.x) && y < static_cast<int>(size.y) &&
               src.getPixel({static_cast<unsigned>(x), static_cast<unsigned>(y)}).a > 0;
    };
    for (int y = 0; y < static_cast<int>(size.y); ++y)
        for (int x = 0; x < static_cast<int>(size.x); ++x)
            if (!opaque(x, y) && (opaque(x - 1, y) || opaque(x + 1, y) || opaque(x, y - 1) || opaque(x, y + 1)))
                img.setPixel({static_cast<unsigned>(x), static_cast<unsigned>(y)}, c);
}

enum Dir { Down, Left, Right, Up };

void drawHero(sf::Image& img, int ox, int oy, int dir, int frame)
{
    const sf::Color skin{240, 198, 156}, hair{116, 64, 34}, tunic{178, 62, 46}, tunicDark{132, 42, 34},
        belt{70, 46, 30}, pants{58, 60, 92}, boots{48, 34, 26}, eye{30, 24, 30}, cape{226, 140, 50};

    const int bob = frame % 2;           // frames 1 and 3 dip by a pixel
    const int stride = frame == 1 ? 1 : frame == 3 ? -1 : 0;
    auto r = [&](int x, int y, int w, int h, sf::Color c) { rect(img, ox + x, oy + y + bob, w, h, c); };
    auto rLeg = [&](int x, int y, int w, int h, sf::Color c) { rect(img, ox + x, oy + y, w, h, c); };

    // Cape behind the body when seen from behind.
    if (dir == Up)
        r(10, 14, 12, 11, cape);

    // Legs: front/back views lift one leg; side views scissor them.
    if (dir == Down || dir == Up) {
        rLeg(11, 23 - (stride > 0), 4, 6, pants);
        rLeg(17, 23 - (stride < 0), 4, 6, pants);
        rLeg(11, 29 - (stride > 0), 4, 2, boots);
        rLeg(17, 29 - (stride < 0), 4, 2, boots);
    } else {
        rLeg(13 - 2 * stride, 23, 4, 6, pants);
        rLeg(15 + 2 * stride, 23, 4, 6, pants);
        rLeg(13 - 2 * stride, 29, 4, 2, boots);
        rLeg(15 + 2 * stride, 29, 4, 2, boots);
    }

    // Front/back arms hang beside the torso and swing opposite to the legs.
    if (dir == Down || dir == Up) {
        r(7, 15 + stride, 3, 7, tunicDark);
        r(22, 15 - stride, 3, 7, tunicDark);
        r(7, 21 + stride, 3, 2, skin);
        r(22, 21 - stride, 3, 2, skin);
    }

    // Torso and belt.
    r(10, 14, 12, 9, tunic);
    r(10, 20, 12, 2, belt);
    if (dir != Up)
        r(15, 20, 2, 2, sf::Color(220, 190, 80));
    if (dir == Left || dir == Right) {
        r(dir == Left ? 19 : 10, 14, 3, 6, cape);
        // Side view: the near arm is drawn over the torso.
        const int ax = dir == Left ? 14 + 2 * stride : 15 - 2 * stride;
        r(ax, 15, 3, 7, tunicDark);
        r(ax, 21, 3, 2, skin);
    }

    // Head.
    r(10, 3, 12, 11, skin);
    switch (dir) {
    case Down:
        r(9, 2, 14, 4, hair);
        r(9, 2, 2, 8, hair);
        r(21, 2, 2, 8, hair);
        r(12, 8, 2, 2, eye);
        r(18, 8, 2, 2, eye);
        r(15, 11, 2, 1, sf::Color(200, 120, 110));
        break;
    case Up: r(9, 2, 14, 11, hair); break;
    case Left:
        r(9, 2, 14, 4, hair);
        r(17, 2, 6, 10, hair);
        r(11, 8, 2, 2, eye);
        break;
    case Right:
        r(9, 2, 14, 4, hair);
        r(9, 2, 6, 10, hair);
        r(19, 8, 2, 2, eye);
        break;
    default: break;
    }
}

void drawSlime(sf::Image& img, int ox, int frame)
{
    // rx, ry per squish frame: resting, flattened, stretched.
    constexpr std::array<std::array<float, 2>, 3> shape{{{11.f, 9.f}, {13.f, 7.f}, {9.5f, 11.f}}};
    const float rx = shape[static_cast<std::size_t>(frame)][0];
    const float ry = shape[static_cast<std::size_t>(frame)][1];
    const float cx = 16.f, cy = 29.f - ry;

    for (int y = 0; y < SpriteFactory::kFrame; ++y)
        for (int x = 0; x < SpriteFactory::kFrame; ++x) {
            const float dx = (x + 0.5f - cx) / rx, dy = (y + 0.5f - cy) / ry;
            if (dx * dx + dy * dy <= 1.f) {
                const std::uint8_t v = dy > 0.35f ? 185 : 235;
                img.setPixel({static_cast<unsigned>(ox + x), static_cast<unsigned>(y)}, sf::Color(v, v, v));
            }
        }
    const int top = static_cast<int>(cy - ry);
    rect(img, ox + static_cast<int>(cx - rx * 0.5f), top + 3, 3, 2, sf::Color::White);
    const int eyeY = static_cast<int>(cy) - 1;
    rect(img, ox + 11, eyeY, 2, 3, sf::Color(25, 25, 35));
    rect(img, ox + 19, eyeY, 2, 3, sf::Color(25, 25, 35));
}

} // namespace

namespace SpriteFactory {

sf::Image playerSheet()
{
    sf::Image img({kFrame * 4u, kFrame * 4u}, sf::Color::Transparent);
    for (int dir = 0; dir < 4; ++dir)
        for (int frame = 0; frame < 4; ++frame)
            drawHero(img, frame * kFrame, dir * kFrame, dir, frame);
    outline(img, sf::Color(28, 18, 22));
    return img;
}

sf::Image slimeSheet()
{
    sf::Image img({kFrame * 3u, static_cast<unsigned>(kFrame)}, sf::Color::Transparent);
    for (int frame = 0; frame < 3; ++frame)
        drawSlime(img, frame * kFrame, frame);
    outline(img, sf::Color(20, 20, 30));
    return img;
}

sf::Image heart()
{
    static constexpr std::array<const char*, 7> rows{
        " XX  XX ",
        "XXXXXXXX",
        "XoXXXXXX",
        "XXXXXXXX",
        " XXXXXX ",
        "  XXXX  ",
        "   XX   ",
    };
    sf::Image img({10u, 9u}, sf::Color::Transparent);
    for (unsigned y = 0; y < rows.size(); ++y)
        for (unsigned x = 0; x < 8; ++x) {
            const char c = rows[y][x];
            if (c != ' ')
                img.setPixel({x + 1, y + 1}, c == 'o' ? sf::Color::White : sf::Color(225, 225, 225));
        }
    outline(img, sf::Color(30, 10, 14));
    return img;
}

} // namespace SpriteFactory
