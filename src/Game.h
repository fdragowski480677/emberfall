#pragma once

#include "Resources.h"

#include <SFML/Graphics.hpp>

#include <memory>
#include <utility>
#include <vector>

class State;

// Owns the window and a stack of states. Only the top state receives input and
// updates; every state is rendered bottom-to-top so overlays (pause, game over)
// can draw on top of the game. Stack changes are deferred until the end of the
// frame so a state may safely pop or replace itself from inside update().
class Game {
public:
    Game();
    ~Game();

    void run();

    void pushState(std::unique_ptr<State> state);
    void popState();
    void replaceAll(std::unique_ptr<State> state);

    sf::RenderWindow& window() { return window_; }
    const Resources& resources() const { return resources_; }

private:
    enum class Op { Push, Pop, Clear };

    void applyPending();

    sf::RenderWindow window_;
    Resources resources_;
    std::vector<std::unique_ptr<State>> states_;
    std::vector<std::pair<Op, std::unique_ptr<State>>> pending_;
};
