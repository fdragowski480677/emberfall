#pragma once

#include <SFML/Graphics/Image.hpp>

// Draws the game's pixel art in code, so the project ships with no image files.
namespace SpriteFactory {

constexpr int kFrame = 32;

// 4 rows (down, left, right, up) x 4 walk frames of 32x32.
sf::Image playerSheet();
// 1 row x 3 squish frames of 32x32, greyscale so it can be tinted per slime kind.
sf::Image slimeSheet();
// 10x9 heart, white so it can be tinted (full / empty / pickup).
sf::Image heart();

} // namespace SpriteFactory
