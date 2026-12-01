#pragma once

#include <SFML/Graphics.hpp>

#include <string>

class Button {
public:
    Button(const sf::Font& font, const std::string& label, sf::Vector2f center, sf::Vector2f size);

    // Returns true once when the button is clicked (press and release inside it).
    bool handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update(const sf::RenderWindow& window);
    void render(sf::RenderTarget& target) const;

private:
    bool contains(sf::Vector2i pixel, const sf::RenderWindow& window) const;

    sf::RectangleShape shape_;
    sf::Text text_;
    bool hovered_ = false;
    bool pressed_ = false;
};
