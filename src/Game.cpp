#include "Game.h"

#include "States/MainMenuState.h"
#include "States/State.h"

#include <algorithm>
#include <optional>

Game::Game()
    : window_(sf::VideoMode({1280u, 720u}), "Emberfall", sf::Style::Titlebar | sf::Style::Close)
{
    window_.setFramerateLimit(120);
    window_.setKeyRepeatEnabled(false);
    pushState(std::make_unique<MainMenuState>(*this));
    applyPending();
}

Game::~Game() = default;

void Game::run()
{
    sf::Clock clock;
    while (window_.isOpen() && !states_.empty()) {
        // Clamp dt so a long stall (window drag, breakpoint) can't tunnel entities through walls.
        const float dt = std::min(clock.restart().asSeconds(), 0.05f);

        while (const std::optional event = window_.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window_.close();
            else if (!states_.empty())
                states_.back()->handleEvent(*event);
            // Apply stack changes before the next event, so it reaches the new top state:
            // two quick Escapes must open and close the pause menu, not open two of them.
            applyPending();
        }

        if (!states_.empty())
            states_.back()->update(dt);
        applyPending();

        window_.clear(sf::Color(18, 16, 24));
        for (auto& state : states_)
            state->render(window_);
        window_.display();
    }
}

void Game::pushState(std::unique_ptr<State> state) { pending_.emplace_back(Op::Push, std::move(state)); }
void Game::popState() { pending_.emplace_back(Op::Pop, nullptr); }

void Game::replaceAll(std::unique_ptr<State> state)
{
    pending_.emplace_back(Op::Clear, nullptr);
    pending_.emplace_back(Op::Push, std::move(state));
}

void Game::applyPending()
{
    // Move out first: a state's destructor/constructor could queue more ops.
    auto ops = std::move(pending_);
    pending_.clear();
    for (auto& [op, state] : ops) {
        switch (op) {
        case Op::Push: states_.push_back(std::move(state)); break;
        case Op::Pop:
            if (!states_.empty())
                states_.pop_back();
            break;
        case Op::Clear: states_.clear(); break;
        }
    }
}
