#pragma once
#include "../utils/vec3d.hpp"

struct CSwitch{

    float activeTime{-1.f};  //Tiempo que el interruptor está activo. Por defecto es permanente.
    float timeLeft{0.f};
    bool isActive{false};
    int doorId{-1};
    vec3D<int> colOn{0,0,0};
    vec3D<int> colOff{0,0,0};

    bool activateSwitch{false};
    bool isBeingPressed{false};
};