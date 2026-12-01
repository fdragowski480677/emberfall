#include "Components/MovementComponent.h"

#include <algorithm>
#include <cmath>

MovementComponent::MovementComponent(float maxSpeed, float acceleration, float deceleration)
    : maxSpeed_(maxSpeed), acceleration_(acceleration), deceleration_(deceleration), limit_(maxSpeed)
{
}

void MovementComponent::accelerate(sf::Vector2f dir, float dt, float speedFactor)
{
    move_ += dir * acceleration_ * dt;
    limit_ = maxSpeed_ * speedFactor;
    steering_ = dir != sf::Vector2f{};
}

void MovementComponent::update(float dt)
{
    const float speed = move_.length();
    if (steering_) {
        if (speed > limit_)
            move_ *= limit_ / speed;
    } else if (speed > 0.f) {
        const float slowed = std::max(0.f, speed - deceleration_ * dt);
        move_ *= slowed / speed;
    }

    impulse_ *= std::exp(-9.f * dt);
    if (impulse_.lengthSquared() < 1.f)
        impulse_ = {};

    steering_ = false;
    limit_ = maxSpeed_;
}

bool MovementComponent::isMoving() const { return move_.lengthSquared() > 64.f; }
