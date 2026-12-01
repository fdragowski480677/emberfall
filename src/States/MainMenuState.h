#pragma once

#include "States/State.h"
#include "UI/Button.h"

#include <random>
#include <vector>

class MainMenuState : public State {
public:
    explicit MainMenuState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target) override;

private:
    struct Ember {
        sf::Vector2f pos;
        float speed;
        float phase;
        float size;
    };

    void startGame();

    sf::Text title_;
    sf::Text subtitle_;
    sf::Text controls_;
    Button play_;
    Button quit_;
    std::vector<Ember> embers_;
    std::mt19937 rng_{std::random_device{}()};
    float time_ = 0.f;
};
