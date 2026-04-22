#pragma once
#include "../utils/vec3d.hpp"

struct CCam{
    vec3D<float> position{};
    vec3D<float> target {};
    vec3D<float> up     {0, 1.0f, 0};
    float        fovy   {};
    float        height {30.f};
    float        zoom   {30.f};
    float        maxZ   {30.f};
    float        minZ   {5.f};
    bool         goingUp{false};
    std::size_t targetID{0};
};