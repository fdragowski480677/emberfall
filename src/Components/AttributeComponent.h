#pragma once

#include <algorithm>

// Health with a short invulnerability window after each hit.
class AttributeComponent {
public:
    AttributeComponent(int maxHp, float invulnerabilityTime)
        : hp_(maxHp), maxHp_(maxHp), invulnerabilityTime_(invulnerabilityTime)
    {
    }

    // Returns false when the hit was ignored (already invulnerable or dead).
    bool takeDamage(int amount)
    {
        if (invulnerable() || !alive())
            return false;
        hp_ = std::max(0, hp_ - amount);
        invulnerableFor_ = invulnerabilityTime_;
        return true;
    }

    void heal(int amount) { hp_ = std::min(maxHp_, hp_ + amount); }
    void update(float dt) { invulnerableFor_ = std::max(0.f, invulnerableFor_ - dt); }

    int hp() const { return hp_; }
    int maxHp() const { return maxHp_; }
    bool alive() const { return hp_ > 0; }
    bool invulnerable() const { return invulnerableFor_ > 0.f; }
    float invulnerableFor() const { return invulnerableFor_; }

private:
    int hp_;
    int maxHp_;
    float invulnerabilityTime_;
    float invulnerableFor_ = 0.f;
};
