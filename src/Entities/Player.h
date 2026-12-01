#pragma once

#include "Entities/Entity.h"

#include <optional>

class Player : public Entity {
public:
    enum Facing { Down = 0, Left = 1, Right = 2, Up = 3 };

    Player(const sf::Texture& texture, sf::Vector2f position);

    void update(float dt, const TileMap& map) override;
    void render(sf::RenderTarget& target) override;

    void setInputEnabled(bool enabled) { inputEnabled_ = enabled; }

    // Area the sword covers this frame, if mid-swing.
    std::optional<sf::FloatRect> attackBox() const;
    // Increments per swing so each enemy is hit at most once per swing.
    int swingId() const { return swingId_; }
    sf::Vector2f facingVector() const;

private:
    void drawSword(sf::RenderTarget& target) const;
    bool attacking() const { return attackTimer_ > 0.f; }

    Facing facing_ = Down;
    bool inputEnabled_ = true;
    float attackTimer_ = 0.f;
    float attackCooldown_ = 0.f;
    int swingId_ = 0;
};
