#pragma once

#include "Entities/Entity.h"

#include <random>

enum class SlimeKind { Green, Blue, King };

// A slime that wanders until the player comes close, then gives chase.
class Enemy : public Entity {
public:
    Enemy(const sf::Texture& texture, sf::Vector2f position, SlimeKind kind, unsigned seed);

    void setTarget(sf::Vector2f target) { target_ = target; }
    void update(float dt, const TileMap& map) override;

    SlimeKind kind() const { return kind_; }
    int contactDamage() const { return kind_ == SlimeKind::King ? 2 : 1; }

    int lastSwingHit = -1; // swing id of the last player attack that hit this slime

private:
    SlimeKind kind_;
    std::mt19937 rng_;
    sf::Vector2f target_;
    sf::Vector2f wanderDir_;
    float wanderTimer_ = 0.f;
};
