#pragma once

#include "States/State.h"
#include "UI/Button.h"

class GameOverState : public State {
public:
    GameOverState(Game& game, int wave, int kills);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target) override;

private:
    sf::Text title_;
    sf::Text stats_;
    Button retry_;
    Button menu_;
    float fade_ = 0.f;
};
