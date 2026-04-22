#pragma once

#include <array>

enum class CooldownType {
        Bscattack = 0
    ,   Shield
    ,   Shoot
    ,   Dash
};

struct CCooldown {
    struct Cooldown {
        float cooldownTime  {0};  // Duración total del cooldown
        float timeRemaining  {0};

        void reset() noexcept{ timeRemaining = cooldownTime; }

        bool isReady() const noexcept { return timeRemaining == 0; }
    };
    
    
    using Container_t = std::array<Cooldown, 4> ;
    Container_t cooldowns {};

    Cooldown& operator[](CooldownType index) { return cooldowns[static_cast<size_t>(index)]; }

    Cooldown const& operator[](CooldownType index) const { return cooldowns[static_cast<size_t>(index)]; }


};
