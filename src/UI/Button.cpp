#include "UI/Button.h"

Button::Button(const sf::Font& font, const std::string& label, sf::Vector2f center, sf::Vector2f size)
    : shape_(size), text_(font, label, 28)
{
    shape_.setOrigin(size / 2.f);
    shape_.setPosition(center);
    shape_.setOutlineThickness(3.f);

    const sf::FloatRect bounds = text_.getLocalBounds();
    text_.setOrigin(bounds.position + bounds.size / 2.f);
    text_.setPosition(center);
}

bool Button::contains(sf::Vector2i pixel, const sf::RenderWindow& window) const
{
    // Menus draw in the default view, so map through it rather than the current one.
    return shape_.getGlobalBounds().contains(window.mapPixelToCoords(pixel, window.getDefaultView()));
}

bool Button::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    if (const auto* press = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (press->button == sf::Mouse::Button::Left && contains(press->position, window))
            pressed_ = true;
    } else if (const auto* release = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (release->button == sf::Mouse::Button::Left) {
            const bool clicked = pressed_ && contains(release->position, window);
            pressed_ = false;
            return clicked;
        }
    }
    return false;
}

void Button::update(const sf::RenderWindow& window)
{
    hovered_ = contains(sf::Mouse::getPosition(window), window);

    if (pressed_ && hovered_) {
        shape_.setFillColor(sf::Color(120, 52, 30));
        shape_.setOutlineColor(sf::Color(255, 190, 90));
    } else if (hovered_) {
        shape_.setFillColor(sf::Color(92, 44, 32));
        shape_.setOutlineColor(sf::Color(255, 160, 70));
    } else {
        shape_.setFillColor(sf::Color(46, 30, 38));
        shape_.setOutlineColor(sf::Color(130, 80, 60));
    }
    text_.setFillColor(hovered_ ? sf::Color(255, 230, 180) : sf::Color(220, 200, 180));
}

void Button::render(sf::RenderTarget& target) const
{
    target.draw(shape_);
    target.draw(text_);
}
