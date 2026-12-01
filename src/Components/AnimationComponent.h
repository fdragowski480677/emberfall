#pragma once

#include <SFML/Graphics/Sprite.hpp>

#include <map>
#include <string>

// Frame animations over a sprite sheet laid out as rows of equal-sized frames.
class AnimationComponent {
public:
    explicit AnimationComponent(sf::Sprite& sprite) : sprite_(sprite) {}

    void add(const std::string& name, int row, int frameCount, sf::Vector2i frameSize, float frameTime);
    void play(const std::string& name, float speed = 1.f);
    void update(float dt);

private:
    struct Animation {
        int row;
        int frameCount;
        sf::Vector2i frameSize;
        float frameTime;
    };

    void applyFrame();

    sf::Sprite& sprite_;
    std::map<std::string, Animation> animations_;
    const Animation* current_ = nullptr;
    std::string currentName_;
    float timer_ = 0.f;
    float speed_ = 1.f;
    int frame_ = 0;
};
