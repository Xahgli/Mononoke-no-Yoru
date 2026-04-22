#pragma once
#include <game/utils/vec3d.hpp>

enum class State_t{

        Stun
    ,   Root
    ,   Knock_Up
    ,   Slow
    ,   None
};

struct CState {

    State_t currentState{ State_t::None };
    float duration { 0 };

    float slowAmount { 1.f };
    float accumulated_dt{0};

    bool debuffApply {false};

    vec3D<float> knockbackDir{};
    float knockbackStrength{};

};