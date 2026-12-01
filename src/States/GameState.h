#pragma once

#include "Entities/Enemy.h"
#include "Entities/Player.h"
#include "States/State.h"
#include "World/TileMap.h"

#include <memory>
#include <random>
#include <vector>

class GameState : public State {
public:
    explicit GameState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target) override;

private:
    struct Pickup {
        sf::Vector2f pos;
        float age = 0.f;
    };

    static sf::Texture makeTexture(const sf::Image& image);
    void startNextWave();
    void resolveCombat();
    void separateEnemies();
    void updateCamera();
    void renderHud(sf::RenderTarget& target);

    std::mt19937 rng_;
    sf::Texture playerTexture_;
    sf::Texture slimeTexture_;
    sf::Texture heartTexture_;
    TileMap map_;
    std::unique_ptr<Player> player_;
    std::vector<std::unique_ptr<Enemy>> enemies_;
    std::vector<Pickup> pickups_;
    sf::View camera_;

    sf::Text hudText_;
    sf::Text banner_;
    int wave_ = 0;
    int kills_ = 0;
    float nextWaveIn_ = 1.5f;
    float bannerTime_ = 0.f;
    bool gameOver_ = false;
};
