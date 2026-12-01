#pragma once

#include <SFML/Graphics/Font.hpp>

// Shared resources. Textures are generated per game session (see SpriteFactory);
// the only external file is a font, looked up from common system locations.
class Resources {
public:
    Resources();
    const sf::Font& font() const { return font_; }

private:
    sf::Font font_;
};
