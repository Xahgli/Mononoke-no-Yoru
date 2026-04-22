#pragma once
#include "../utils/vec3d.hpp"

struct CDoor{
    vec3D<float> posIni{0.f, 0.f, 0.f};
    vec3D<float> posFin{0.f, 0.f, 0.f};
    bool locked{false};
};