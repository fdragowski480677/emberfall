#pragma once

#include <SFML/Graphics/Rect.hpp>

// Axis-aligned collision box centred on the entity's position (its "feet").
class HitboxComponent {
public:
    explicit HitboxComponent(sf::Vector2f size) : size_(size) {}

    sf::FloatRect bounds(sf::Vector2f position) const { return {position - size_ / 2.f, size_}; }
    sf::Vector2f size() const { return size_; }

private:
    sf::Vector2f size_;
};
