#pragma once

#include "Components/AnimationComponent.h"
#include "Components/AttributeComponent.h"
#include "Components/HitboxComponent.h"
#include "Components/MovementComponent.h"

#include <SFML/Graphics.hpp>

class TileMap;

class Entity {
public:
    Entity(const sf::Texture& texture, sf::Vector2f position, MovementComponent movement,
           HitboxComponent hitbox, AttributeComponent attributes);
    virtual ~Entity() = default;

    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;

    virtual void update(float dt, const TileMap& map) = 0;
    virtual void render(sf::RenderTarget& target);

    sf::Vector2f position() const { return position_; }
    sf::FloatRect hitbox() const { return hitbox_.bounds(position_); }
    MovementComponent& movement() { return movement_; }
    AttributeComponent& attributes() { return attributes_; }
    const AttributeComponent& attributes() const { return attributes_; }

    // Moves by `delta`, one axis at a time, refusing to enter solid tiles.
    // Returns {blockedX, blockedY}.
    std::pair<bool, bool> moveBy(sf::Vector2f delta, const TileMap& map);

protected:
    void moveWithVelocity(float dt, const TileMap& map);
    void syncSprite() { sprite_.setPosition(position_); }

    sf::Sprite sprite_; // declared before animation_, which holds a reference to it
    sf::Vector2f position_;
    sf::Color tint_ = sf::Color::White;
    MovementComponent movement_;
    HitboxComponent hitbox_;
    AttributeComponent attributes_;
    AnimationComponent animation_;
};
