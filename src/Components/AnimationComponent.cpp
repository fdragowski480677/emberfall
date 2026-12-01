#include "Components/AnimationComponent.h"

void AnimationComponent::add(const std::string& name, int row, int frameCount, sf::Vector2i frameSize,
                             float frameTime)
{
    animations_[name] = Animation{row, frameCount, frameSize, frameTime};
    if (!current_)
        play(name);
}

void AnimationComponent::play(const std::string& name, float speed)
{
    speed_ = speed;
    if (name == currentName_)
        return;
    const auto it = animations_.find(name);
    if (it == animations_.end())
        return;
    current_ = &it->second;
    currentName_ = name;
    timer_ = 0.f;
    frame_ = 0;
    applyFrame();
}

void AnimationComponent::update(float dt)
{
    if (!current_ || current_->frameCount <= 1)
        return;
    timer_ += dt * speed_;
    while (timer_ >= current_->frameTime) {
        timer_ -= current_->frameTime;
        frame_ = (frame_ + 1) % current_->frameCount;
    }
    applyFrame();
}

void AnimationComponent::applyFrame()
{
    const sf::Vector2i size = current_->frameSize;
    sprite_.setTextureRect(sf::IntRect({frame_ * size.x, current_->row * size.y}, size));
}
