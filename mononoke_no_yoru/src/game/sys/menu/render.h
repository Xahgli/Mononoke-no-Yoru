#pragma once
#include <game/types.hpp>
#include "../../../engine/render/facadeMan.hpp"
#include <engine/inputypes.h>
#include "menutypes.hpp"

struct MRenderSystem {
    MRenderSystem();
    ~MRenderSystem();
    void update(int&, FacadeMan&, MenuTypes) noexcept;
    void init(FacadeMan&);
    void drawMainMenu(FacadeMan&,int) noexcept;
    void drawControls(FacadeMan&) noexcept;

private:
    TextureInfo fondo;
    TextureInfo displa_controls;
    std::pair<TextureInfo,TextureInfo> new_game;
    std::pair<TextureInfo,TextureInfo> options;
    std::pair<TextureInfo,TextureInfo> controls;
    std::pair<TextureInfo,TextureInfo> exit;
    int frames{0};
    int currentFrame{0};
    float timer{0.0f};
};