#pragma once

#include "../../engine/render/rendertypes.h"
#include <engine/render/renderer.hpp>

struct CRender {
    float w{4.f}, h{8.f}, l{4.f}; // widht, height, lenght
    int r{0}, g{0}, b{0}, a{0};
    RenderObjectType type{};
    ModelInfo modInfo{};
};