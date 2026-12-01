#include "Entities/Player.h"

#include "Graphics/SpriteFactory.h"
#include "World/TileMap.h"

#include <array>
#include <cmath>
#include <string>

namespace {
constexpr float kSwingTime = 0.22f;
constexpr float kSwingCooldown = 0.38f;
constexpr std::array<const char*, 4> kDirNames{"down", "left", "right", "up"};
} // namespace

Player::Player(const sf::Texture& texture, sf::Vector2f position)
    : Entity(texture, position, MovementComponent(150.f, 1100.f, 1300.f), HitboxComponent({14.f, 10.f}),
             AttributeComponent(5, 1.0f))
{
    const sf::Vector2i frame{SpriteFactory::kFrame, SpriteFactory::kFrame};
    for (int dir = 0; dir < 4; ++dir) {
        const std::string name = kDirNames[static_cast<std::size_t>(dir)];
        animation_.add("idle_" + name, dir, 1, frame, 1.f);
        animation_.add("walk_" + name, dir, 4, frame, 0.12f);
    }
    animation_.play("idle_down");
}

void Player::update(float dt, const TileMap& map)
{
    using Key = sf::Keyboard::Key;
    auto down = [this](Key a, Key b) { return inputEnabled_ && (sf::Keyboard::isKeyPressed(a) || sf::Keyboard::isKeyPressed(b)); };

    sf::Vector2f dir;
    if (down(Key::W, Key::Up))
        dir.y -= 1.f;
    if (down(Key::S, Key::Down))
        dir.y += 1.f;
    if (down(Key::A, Key::Left))
        dir.x -= 1.f;
    if (down(Key::D, Key::Right))
        dir.x += 1.f;
    if (dir != sf::Vector2f{}) {
        dir = dir.normalized();
        if (!attacking()) // facing is locked during a swing
            facing_ = std::abs(dir.x) > std::abs(dir.y) ? (dir.x < 0 ? Left : Right) : (dir.y < 0 ? Up : Down);
    }

    attackTimer_ -= dt;
    attackCooldown_ -= dt;
    const bool wantsAttack = inputEnabled_ && (sf::Keyboard::isKeyPressed(Key::Space) ||
                                               sf::Mouse::isButtonPressed(sf::Mouse::Button::Left));
    if (wantsAttack && attackCooldown_ <= 0.f) {
        attackTimer_ = kSwingTime;
        attackCooldown_ = kSwingCooldown;
        ++swingId_;
    }

    movement_.accelerate(dir, dt, attacking() ? 0.35f : 1.f);
    movement_.update(dt);
    moveWithVelocity(dt, map);
    attributes_.update(dt);

    const std::string name = kDirNames[facing_];
    animation_.play((movement_.isMoving() ? "walk_" : "idle_") + name);
    animation_.update(dt);
    syncSprite();
}

sf::Vector2f Player::facingVector() const
{
    switch (facing_) {
    case Left: return {-1.f, 0.f};
    case Right: return {1.f, 0.f};
    case Up: return {0.f, -1.f};
    default: return {0.f, 1.f};
    }
}

std::optional<sf::FloatRect> Player::attackBox() const
{
    if (!attacking())
        return std::nullopt;
    const sf::Vector2f center = position_ + sf::Vector2f{0.f, -8.f} + facingVector() * 22.f;
    return sf::FloatRect(center - sf::Vector2f{19.f, 19.f}, {38.f, 38.f});
}

void Player::render(sf::RenderTarget& target)
{
    const bool swordBehind = facing_ == Up;
    if (attacking() && swordBehind)
        drawSword(target);
    Entity::render(target);
    if (attacking() && !swordBehind)
        drawSword(target);
}

void Player::drawSword(sf::RenderTarget& target) const
{
    const float base = facing_ == Right ? 0.f : facing_ == Down ? 90.f : facing_ == Left ? 180.f : -90.f;
    const float progress = 1.f - attackTimer_ / kSwingTime;
    const sf::Vector2f hand = position_ + sf::Vector2f{0.f, -9.f};

    // A fading trail of earlier blade positions sells the arc.
    for (int i = 3; i >= 0; --i) {
        const float p = std::max(0.f, progress - i * 0.08f);
        sf::RectangleShape blade({22.f, i == 0 ? 4.f : 6.f});
        blade.setOrigin({-5.f, blade.getSize().y / 2.f});
        blade.setPosition(hand);
        blade.setRotation(sf::degrees(base - 75.f + 150.f * p));
        blade.setFillColor(i == 0 ? sf::Color(230, 235, 245) : sf::Color(255, 220, 150, static_cast<std::uint8_t>(90 - i * 25)));
        target.draw(blade);
    }
    sf::RectangleShape hilt({6.f, 6.f});
    hilt.setOrigin({3.f, 3.f});
    hilt.setPosition(hand);
    hilt.setFillColor(sf::Color(120, 80, 40));
    target.draw(hilt);
}
