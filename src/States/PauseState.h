#pragma once

#include "States/State.h"
#include "UI/Button.h"

class PauseState : public State {
public:
    explicit PauseState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target) override;

private:
    sf::Text title_;
    Button resume_;
    Button menu_;
};
