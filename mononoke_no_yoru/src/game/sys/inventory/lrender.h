#pragma once
#include <game/types.hpp>
#include "../../../engine/render/facadeMan.hpp"

struct LRenderSystem {
    LRenderSystem();
    ~LRenderSystem();
    void update(FacadeMan&) noexcept;
    void init(FacadeMan&);

private:
    TextureInfo fondo;

};