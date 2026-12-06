#include "States/GameState.h"

#include "Game.h"
#include "Graphics/SpriteFactory.h"
#include "States/GameOverState.h"
#include "States/PauseState.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
constexpr int kMapWidth = 64;
constexpr int kMapHeight = 48;
constexpr float kTileSize = 32.f;
const sf::Vector2f kCameraSize{640.f, 360.f}; // half the window: 2x pixel zoom
constexpr int kSpawnSteps = 24;               // farthest walk (in tiles) a new slime starts from
} // namespace

sf::Texture GameState::makeTexture(const sf::Image& image)
{
    sf::Texture texture;
    if (!texture.loadFromImage(image))
        throw std::runtime_error("failed to upload generated texture");
    return texture;
}

GameState::GameState(Game& game)
    : State(game), rng_(std::random_device{}()), playerTexture_(makeTexture(SpriteFactory::playerSheet())),
      slimeTexture_(makeTexture(SpriteFactory::slimeSheet())), heartTexture_(makeTexture(SpriteFactory::heart())),
      map_(kMapWidth, kMapHeight, kTileSize, rng_()), camera_(map_.center(), kCameraSize),
      hudText_(game.resources().font(), "", 24), banner_(game.resources().font(), "", 54)
{
    player_ = std::make_unique<Player>(playerTexture_, map_.center());
    hudText_.setFillColor(sf::Color(240, 225, 200));
    hudText_.setOutlineColor(sf::Color(20, 14, 18));
    hudText_.setOutlineThickness(2.f);
    banner_.setOutlineColor(sf::Color(40, 14, 10));
    banner_.setOutlineThickness(4.f);
    updateCamera();
}

void GameState::handleEvent(const sf::Event& event)
{
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape || key->code == sf::Keyboard::Key::P)
            game_.pushState(std::make_unique<PauseState>(game_));
    } else if (event.is<sf::Event::FocusLost>()) {
        game_.pushState(std::make_unique<PauseState>(game_));
    }
}

void GameState::startNextWave()
{
    ++wave_;
    const bool kingWave = wave_ % 5 == 0;
    const int count = 2 + wave_ * 2;
    const float blueChance = std::min(0.6f, 0.12f * static_cast<float>(wave_ - 1));
    std::uniform_real_distribution<float> unit(0.f, 1.f);

    // Slimes appear just out of sight (the margin covers the King's doubled sprite).
    const sf::Vector2f margin{64.f, 64.f};
    const sf::FloatRect hidden(camera_.getCenter() - kCameraSize / 2.f - margin, kCameraSize + margin * 2.f);
    for (int i = 0; i < count; ++i) {
        const SlimeKind kind = unit(rng_) < blueChance ? SlimeKind::Blue : SlimeKind::Green;
        enemies_.push_back(
            std::make_unique<Enemy>(slimeTexture_, map_.spawnPoint(rng_, hidden, kSpawnSteps), kind, rng_()));
    }
    if (kingWave)
        enemies_.push_back(std::make_unique<Enemy>(slimeTexture_, map_.spawnPoint(rng_, hidden, kSpawnSteps),
                                                   SlimeKind::King, rng_()));

    banner_.setString(kingWave ? "Wave " + std::to_string(wave_) + "  -  a Slime King stirs!"
                               : "Wave " + std::to_string(wave_));
    banner_.setFillColor(kingWave ? sf::Color(255, 130, 80) : sf::Color(255, 210, 140));
    const sf::FloatRect b = banner_.getLocalBounds();
    banner_.setOrigin(b.position + b.size / 2.f);
    bannerTime_ = 2.5f;
}

void GameState::update(float dt)
{
    player_->setInputEnabled(game_.window().hasFocus());
    player_->update(dt, map_);
    map_.updateFlow(player_->position());
    for (auto& enemy : enemies_) {
        enemy->setTarget(player_->position());
        enemy->update(dt, map_);
    }
    separateEnemies();
    resolveCombat();

    // Hearts restore one point and vanish after 12 seconds.
    for (Pickup& p : pickups_)
        p.age += dt;
    const sf::FloatRect playerBox = player_->hitbox();
    std::erase_if(pickups_, [&](const Pickup& p) {
        const sf::FloatRect box(p.pos - sf::Vector2f{8.f, 8.f}, {16.f, 16.f});
        if (box.findIntersection(playerBox) && player_->attributes().hp() < player_->attributes().maxHp()) {
            player_->attributes().heal(1);
            return true;
        }
        return p.age > 12.f;
    });

    if (enemies_.empty()) {
        nextWaveIn_ -= dt;
        if (nextWaveIn_ <= 0.f) {
            startNextWave();
            nextWaveIn_ = 3.f;
        }
    }
    bannerTime_ = std::max(0.f, bannerTime_ - dt);

    if (!player_->attributes().alive() && !gameOver_) {
        gameOver_ = true;
        game_.pushState(std::make_unique<GameOverState>(game_, wave_, kills_));
    }

    updateCamera();
}

void GameState::resolveCombat()
{
    std::uniform_real_distribution<float> unit(0.f, 1.f);

    if (const auto swing = player_->attackBox()) {
        for (auto& enemy : enemies_) {
            if (enemy->lastSwingHit == player_->swingId() || !swing->findIntersection(enemy->hitbox()))
                continue;
            enemy->lastSwingHit = player_->swingId();
            if (enemy->attributes().takeDamage(1)) {
                sf::Vector2f away = enemy->position() - player_->position();
                away = away.lengthSquared() > 0.f ? away.normalized() : player_->facingVector();
                const float force = enemy->kind() == SlimeKind::King ? 220.f : 420.f;
                enemy->movement().addImpulse(away * force);
            }
        }
    }

    for (auto& enemy : enemies_) {
        if (!enemy->hitbox().findIntersection(player_->hitbox()))
            continue;
        if (player_->attributes().takeDamage(enemy->contactDamage())) {
            sf::Vector2f away = player_->position() - enemy->position();
            away = away.lengthSquared() > 0.f ? away.normalized() : sf::Vector2f{0.f, 1.f};
            player_->movement().addImpulse(away * 380.f);
        }
    }

    for (const auto& enemy : enemies_) {
        if (enemy->attributes().alive())
            continue;
        ++kills_;
        const float dropChance = enemy->kind() == SlimeKind::King ? 1.f : 0.18f;
        if (unit(rng_) < dropChance)
            pickups_.push_back({enemy->position()});
    }
    std::erase_if(enemies_, [](const auto& e) { return !e->attributes().alive(); });
}

void GameState::separateEnemies()
{
    // Cheap pairwise push so slimes form a crowd instead of a single stacked blob.
    for (std::size_t i = 0; i < enemies_.size(); ++i) {
        for (std::size_t j = i + 1; j < enemies_.size(); ++j) {
            Enemy& a = *enemies_[i];
            Enemy& b = *enemies_[j];
            const float minDist = (a.hitbox().size.x + b.hitbox().size.x) * 0.5f;
            const sf::Vector2f d = a.position() - b.position();
            const float dist = d.length();
            if (dist >= minDist)
                continue;
            // Slimes spawned on the same tile sit exactly on top of each other; split them sideways.
            const sf::Vector2f away = dist > 0.001f ? d / dist : sf::Vector2f{1.f, 0.f};
            const sf::Vector2f push = away * ((minDist - dist) * 0.5f);
            a.moveBy(push, map_);
            b.moveBy(-push, map_);
        }
    }
}

void GameState::updateCamera()
{
    const sf::Vector2f half = kCameraSize / 2.f;
    const sf::Vector2f world = map_.sizePx();
    const sf::Vector2f p = player_->position();
    camera_.setCenter({std::clamp(p.x, half.x, world.x - half.x), std::clamp(p.y, half.y, world.y - half.y)});
}

void GameState::render(sf::RenderTarget& target)
{
    target.setView(camera_);
    map_.render(target);

    sf::Sprite heart(heartTexture_);
    heart.setOrigin({5.f, 4.5f});
    for (const Pickup& p : pickups_) {
        if (p.age > 9.f && static_cast<int>(p.age * 8.f) % 2 == 0)
            continue; // blink before expiring
        heart.setPosition(p.pos + sf::Vector2f{0.f, std::sin(p.age * 4.f) * 2.f - 6.f});
        heart.setScale({1.4f, 1.4f});
        heart.setColor(sf::Color(240, 60, 80));
        target.draw(heart);
    }

    // Draw back-to-front by feet position so overlapping sprites layer correctly.
    std::vector<Entity*> drawOrder{player_.get()};
    for (auto& e : enemies_)
        drawOrder.push_back(e.get());
    std::sort(drawOrder.begin(), drawOrder.end(),
              [](const Entity* a, const Entity* b) { return a->position().y < b->position().y; });
    for (Entity* e : drawOrder)
        e->render(target);

    renderHud(target);
}

void GameState::renderHud(sf::RenderTarget& target)
{
    target.setView(target.getDefaultView());
    const sf::Vector2f screen = target.getDefaultView().getSize();

    sf::Sprite heart(heartTexture_);
    heart.setScale({4.f, 4.f});
    const AttributeComponent& hp = player_->attributes();
    for (int i = 0; i < hp.maxHp(); ++i) {
        heart.setPosition({20.f + i * 44.f, 18.f});
        heart.setColor(i < hp.hp() ? sf::Color(235, 50, 64) : sf::Color(70, 56, 66));
        target.draw(heart);
    }

    hudText_.setString("Wave " + std::to_string(wave_) + "    Slain " + std::to_string(kills_) + "    Slimes left " +
                       std::to_string(enemies_.size()));
    const sf::FloatRect b = hudText_.getLocalBounds();
    hudText_.setOrigin({b.position.x + b.size.x, b.position.y});
    hudText_.setPosition({screen.x - 20.f, 22.f});
    target.draw(hudText_);

    if (bannerTime_ > 0.f) {
        const float alpha = std::min(1.f, bannerTime_ / 0.6f);
        sf::Color c = banner_.getFillColor();
        c.a = static_cast<std::uint8_t>(255 * alpha);
        banner_.setFillColor(c);
        sf::Color o = banner_.getOutlineColor();
        o.a = c.a;
        banner_.setOutlineColor(o);
        banner_.setPosition({screen.x / 2.f, screen.y * 0.3f});
        target.draw(banner_);
    }
}
