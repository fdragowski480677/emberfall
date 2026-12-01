#include "States/GameOverState.h"

#include "Game.h"
#include "States/GameState.h"
#include "States/MainMenuState.h"

#include <algorithm>
#include <string>

GameOverState::GameOverState(Game& game, int wave, int kills)
    : State(game), title_(game.resources().font(), "You have fallen", 72),
      stats_(game.resources().font(),
             "Reached wave " + std::to_string(wave) + "   -   " + std::to_string(kills) + " slimes slain", 28),
      retry_(game.resources().font(), "Try Again", {640.f, 420.f}, {300.f, 64.f}),
      menu_(game.resources().font(), "Main Menu", {640.f, 510.f}, {300.f, 64.f})
{
    title_.setFillColor(sf::Color(240, 90, 70));
    title_.setOutlineColor(sf::Color(40, 10, 10));
    title_.setOutlineThickness(4.f);
    for (sf::Text* t : {&title_, &stats_}) {
        const sf::FloatRect b = t->getLocalBounds();
        t->setOrigin(b.position + b.size / 2.f);
    }
    title_.setPosition({640.f, 230.f});
    stats_.setPosition({640.f, 315.f});
    stats_.setFillColor(sf::Color(230, 210, 190));
}

void GameOverState::handleEvent(const sf::Event& event)
{
    if (fade_ < 0.5f)
        return; // ignore the click that may still be held from fighting
    if (retry_.handleEvent(event, game_.window()))
        game_.replaceAll(std::make_unique<GameState>(game_));
    if (menu_.handleEvent(event, game_.window()))
        game_.replaceAll(std::make_unique<MainMenuState>(game_));
    if (const auto* key = event.getIf<sf::Event::KeyPressed>())
        if (key->code == sf::Keyboard::Key::Enter)
            game_.replaceAll(std::make_unique<GameState>(game_));
}

void GameOverState::update(float dt)
{
    fade_ = std::min(1.f, fade_ + dt * 1.5f);
    retry_.update(game_.window());
    menu_.update(game_.window());
}

void GameOverState::render(sf::RenderTarget& target)
{
    target.setView(target.getDefaultView());
    sf::RectangleShape dim(target.getDefaultView().getSize());
    dim.setFillColor(sf::Color(30, 4, 6, static_cast<std::uint8_t>(200 * fade_)));
    target.draw(dim);
    if (fade_ < 0.5f)
        return;
    target.draw(title_);
    target.draw(stats_);
    retry_.render(target);
    menu_.render(target);
}
