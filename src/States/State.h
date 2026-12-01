#pragma once

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

class Game;

class State {
public:
    explicit State(Game& game) : game_(game) {}
    virtual ~State() = default;

    State(const State&) = delete;
    State& operator=(const State&) = delete;

    virtual void handleEvent(const sf::Event&) {}
    virtual void update(float /*dt*/) {}
    virtual void render(sf::RenderTarget& target) = 0;

protected:
    Game& game_;
};
