#include "Entities/Entity.h"

#include "World/TileMap.h"

Entity::Entity(const sf::Texture& texture, sf::Vector2f position, MovementComponent movement,
               HitboxComponent hitbox, AttributeComponent attributes)
    : sprite_(texture), position_(position), movement_(movement), hitbox_(hitbox), attributes_(attributes),
      animation_(sprite_)
{
    // Frames are 32x32 with the feet near the bottom; anchor the sprite there.
    sprite_.setOrigin({16.f, 27.f});
    syncSprite();
}

std::pair<bool, bool> Entity::moveBy(sf::Vector2f delta, const TileMap& map)
{
    bool blockedX = false, blockedY = false;
    position_.x += delta.x;
    if (map.collides(hitbox())) {
        position_.x -= delta.x;
        blockedX = true;
    }
    position_.y += delta.y;
    if (map.collides(hitbox())) {
        position_.y -= delta.y;
        blockedY = true;
    }
    return {blockedX, blockedY};
}

void Entity::moveWithVelocity(float dt, const TileMap& map)
{
    const auto [blockedX, blockedY] = moveBy(movement_.velocity() * dt, map);
    if (blockedX)
        movement_.stopX();
    if (blockedY)
        movement_.stopY();
}

void Entity::render(sf::RenderTarget& target)
{
    const sf::Vector2f box = hitbox_.size();
    sf::CircleShape shadow(box.x * 0.65f);
    shadow.setOrigin({shadow.getRadius(), shadow.getRadius()});
    shadow.setScale({1.f, 0.4f});
    shadow.setPosition(position_ + sf::Vector2f{0.f, box.y * 0.5f});
    shadow.setFillColor(sf::Color(0, 0, 0, 70));
    target.draw(shadow);

    // Blink while invulnerable after a hit.
    const bool blink = attributes_.invulnerable() && static_cast<int>(attributes_.invulnerableFor() * 20.f) % 2 == 0;
    sprite_.setColor(blink ? sf::Color(255, 255, 255, 90) : tint_);
    target.draw(sprite_);
}
