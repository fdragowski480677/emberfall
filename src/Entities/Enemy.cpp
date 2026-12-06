#include "Entities/Enemy.h"

#include "Graphics/SpriteFactory.h"
#include "World/TileMap.h"

#include <cmath>

namespace {

struct SlimeStats {
    float speed;
    int hp;
    sf::Vector2f hitbox;
    float scale;
    sf::Color tint;
    float aggroRange;
};

SlimeStats statsFor(SlimeKind kind)
{
    switch (kind) {
    case SlimeKind::Blue: return {105.f, 3, {20.f, 12.f}, 1.f, {110, 170, 255}, 300.f};
    case SlimeKind::King: return {62.f, 14, {28.f, 20.f}, 2.f, {235, 120, 70}, 480.f};
    default: return {72.f, 2, {20.f, 12.f}, 1.f, {130, 230, 110}, 240.f};
    }
}

} // namespace

Enemy::Enemy(const sf::Texture& texture, sf::Vector2f position, SlimeKind kind, unsigned seed)
    : Entity(texture, position, MovementComponent(statsFor(kind).speed, 600.f, 500.f),
             HitboxComponent(statsFor(kind).hitbox), AttributeComponent(statsFor(kind).hp, 0.15f)),
      kind_(kind), rng_(seed)
{
    const SlimeStats s = statsFor(kind);
    tint_ = s.tint;
    sprite_.setScale({s.scale, s.scale});
    animation_.add("hop", 0, 3, {SpriteFactory::kFrame, SpriteFactory::kFrame}, 0.16f);
}

void Enemy::update(float dt, const TileMap& map)
{
    const SlimeStats s = statsFor(kind_);
    attributes_.update(dt);

    const sf::Vector2f toTarget = target_ - position_;
    const float distance = toTarget.length();
    // On the same tile head straight for the player; otherwise follow the path around obstacles.
    const sf::Vector2f path = map.flowDirection(position_);
    const bool chasing = path != sf::Vector2f{} || distance < 48.f;
    const bool alert = distance < s.aggroRange;

    sf::Vector2f dir;
    if (chasing) {
        dir = path != sf::Vector2f{} ? path : distance > 1.f ? toTarget / distance : sf::Vector2f{};
    } else {
        wanderTimer_ -= dt;
        if (wanderTimer_ <= 0.f) {
            std::uniform_real_distribution<float> unit(0.f, 1.f);
            wanderTimer_ = 1.f + unit(rng_) * 1.5f;
            if (unit(rng_) < 0.35f) {
                wanderDir_ = {};
            } else {
                const float angle = unit(rng_) * 6.2831853f;
                wanderDir_ = {std::cos(angle), std::sin(angle)};
            }
        }
        dir = wanderDir_;
    }

    movement_.accelerate(dir, dt, chasing ? (alert ? 1.f : 0.7f) : 0.45f);
    movement_.update(dt);
    const auto [blockedX, blockedY] = moveBy(movement_.velocity() * dt, map);
    if (blockedX)
        movement_.stopX();
    if (blockedY)
        movement_.stopY();
    if (!chasing && (blockedX || blockedY))
        wanderTimer_ = 0.f; // pick a new direction instead of pushing into a tree

    animation_.play("hop", alert ? 1.7f : 1.f);
    animation_.update(dt);
    syncSprite();
}
