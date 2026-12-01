#include "States/PauseState.h"

#include "Game.h"
#include "States/MainMenuState.h"

PauseState::PauseState(Game& game)
    : State(game), title_(game.resources().font(), "Paused", 72),
      resume_(game.resources().font(), "Resume", {640.f, 380.f}, {300.f, 64.f}),
      menu_(game.resources().font(), "Main Menu", {640.f, 470.f}, {300.f, 64.f})
{
    title_.setFillColor(sf::Color(255, 210, 150));
    const sf::FloatRect b = title_.getLocalBounds();
    title_.setOrigin(b.position + b.size / 2.f);
    title_.setPosition({640.f, 250.f});
}

void PauseState::handleEvent(const sf::Event& event)
{
    if (resume_.handleEvent(event, game_.window()))
        game_.popState();
    if (menu_.handleEvent(event, game_.window()))
        game_.replaceAll(std::make_unique<MainMenuState>(game_));
    if (const auto* key = event.getIf<sf::Event::KeyPressed>())
        if (key->code == sf::Keyboard::Key::Escape || key->code == sf::Keyboard::Key::P)
            game_.popState();
}

void PauseState::update(float)
{
    resume_.update(game_.window());
    menu_.update(game_.window());
}

void PauseState::render(sf::RenderTarget& target)
{
    target.setView(target.getDefaultView());
    sf::RectangleShape dim(target.getDefaultView().getSize());
    dim.setFillColor(sf::Color(10, 6, 12, 170));
    target.draw(dim);
    target.draw(title_);
    resume_.render(target);
    menu_.render(target);
}
