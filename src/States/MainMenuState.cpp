#include "States/MainMenuState.h"

#include "Game.h"
#include "States/GameState.h"

#include <cmath>

namespace {
void centerOrigin(sf::Text& text)
{
    const sf::FloatRect b = text.getLocalBounds();
    text.setOrigin(b.position + b.size / 2.f);
}
} // namespace

MainMenuState::MainMenuState(Game& game)
    : State(game), title_(game.resources().font(), "EMBERFALL", 96),
      subtitle_(game.resources().font(), "hold the glade against the slime tide", 24),
      controls_(game.resources().font(), "WASD / arrows: move     Space / left click: swing     Esc: pause", 18),
      play_(game.resources().font(), "New Game", {640.f, 400.f}, {300.f, 64.f}),
      quit_(game.resources().font(), "Quit", {640.f, 490.f}, {300.f, 64.f})
{
    title_.setFillColor(sf::Color(255, 170, 80));
    title_.setOutlineColor(sf::Color(90, 30, 20));
    title_.setOutlineThickness(4.f);
    centerOrigin(title_);
    title_.setPosition({640.f, 200.f});

    subtitle_.setFillColor(sf::Color(220, 190, 170));
    centerOrigin(subtitle_);
    subtitle_.setPosition({640.f, 285.f});

    controls_.setFillColor(sf::Color(150, 130, 130));
    centerOrigin(controls_);
    controls_.setPosition({640.f, 670.f});

    std::uniform_real_distribution<float> x(0.f, 1280.f), y(0.f, 720.f), unit(0.f, 1.f);
    for (int i = 0; i < 90; ++i)
        embers_.push_back({{x(rng_), y(rng_)}, 20.f + unit(rng_) * 60.f, unit(rng_) * 6.28f, 1.5f + unit(rng_) * 3.f});
}

void MainMenuState::startGame() { game_.replaceAll(std::make_unique<GameState>(game_)); }

void MainMenuState::handleEvent(const sf::Event& event)
{
    if (play_.handleEvent(event, game_.window()))
        startGame();
    if (quit_.handleEvent(event, game_.window()))
        game_.window().close();
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Enter)
            startGame();
        else if (key->code == sf::Keyboard::Key::Escape)
            game_.window().close();
    }
}

void MainMenuState::update(float dt)
{
    time_ += dt;
    std::uniform_real_distribution<float> x(0.f, 1280.f);
    for (Ember& e : embers_) {
        e.pos.y -= e.speed * dt;
        e.pos.x += std::sin(time_ * 1.3f + e.phase) * 15.f * dt;
        if (e.pos.y < -10.f)
            e.pos = {x(rng_), 730.f};
    }
    play_.update(game_.window());
    quit_.update(game_.window());
}

void MainMenuState::render(sf::RenderTarget& target)
{
    target.setView(target.getDefaultView());

    sf::RectangleShape glow({1280.f, 260.f});
    glow.setPosition({0.f, 460.f});
    glow.setFillColor(sf::Color(70, 24, 20, 120));
    target.draw(glow);

    sf::CircleShape dot;
    for (const Ember& e : embers_) {
        dot.setRadius(e.size);
        const float flicker = 0.6f + 0.4f * std::sin(time_ * 6.f + e.phase);
        dot.setFillColor(sf::Color(255, static_cast<std::uint8_t>(120 + 80 * flicker), 50,
                                   static_cast<std::uint8_t>(200 * flicker)));
        dot.setPosition(e.pos);
        target.draw(dot);
    }

    target.draw(title_);
    target.draw(subtitle_);
    play_.render(target);
    quit_.render(target);
    target.draw(controls_);
}
