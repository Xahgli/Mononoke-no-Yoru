#pragma once
#include <game/cmps/state.hpp>
struct CDamage
{
    int damage {0};
    State_t debuf_t{ State_t::None };
    float debuf_duration{0};
    float slow_percent{1};
};
