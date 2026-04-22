#pragma once
#include <game/types.hpp>
#include "../../../engine/render/facadeMan.hpp"
#include <engine/inputypes.h>

struct PRenderSystem {
    PRenderSystem();
    ~PRenderSystem();
    void update(int&, FacadeMan&) noexcept;
    void init(FacadeMan&);


private:
    TextureInfo fondo;
    std::pair<TextureInfo,TextureInfo> resume;
    std::pair<TextureInfo,TextureInfo> exit;

};