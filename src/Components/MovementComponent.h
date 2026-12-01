#pragma once

#include <SFML/System/Vector2.hpp>

// Accelerated movement with friction. Steering ("move") is capped at the max
// speed; knockback ("impulse") is tracked separately and decays on its own so
// a hit can push an entity faster than it can walk.
class MovementComponent {
public:
    MovementComponent(float maxSpeed, float acceleration, float deceleration);

    // dir: unit vector or zero. speedFactor scales the cap for this frame (e.g. while attacking).
    void accelerate(sf::Vector2f dir, float dt, float speedFactor = 1.f);
    void addImpulse(sf::Vector2f impulse) { impulse_ += impulse; }
    void update(float dt);

    sf::Vector2f velocity() const { return move_ + impulse_; }
    bool isMoving() const;
    void stopX() { move_.x = impulse_.x = 0.f; }
    void stopY() { move_.y = impulse_.y = 0.f; }

private:
    sf::Vector2f move_;
    sf::Vector2f impulse_;
    float maxSpeed_;
    float acceleration_;
    float deceleration_;
    float limit_;
    bool steering_ = false;
};
