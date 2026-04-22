#pragma once
#include <engine/render/facadeMan.hpp>
#include <game/types.hpp>

// Forward declarations
struct ImFont;

struct HUDSystem {
    HUDSystem() = default;
    void init(FacadeMan&) noexcept;
    void update(LevelManager&) noexcept;
    void drawLife(const int, const int) noexcept;
    void drawMana(const float, const float, const float) noexcept;
    void drawColdDowns( const float, const float, const float) noexcept;
    void drawState(const Modes) noexcept;

private:

    ImFont* font{nullptr};
// -------------------------------------------
// Elementos graficos del HUD 
//--------------------------------------------
    //--------------------------------------------
    // Barras de vida/mana
    //--------------------------------------------

    TextureInfo vida;
    TextureInfo barra_vida;
    TextureInfo mana;
    TextureInfo barra_mana;
    TextureInfo barra_mana_regen;

    //--------------------------------------------
    // Coldowns 
    //--------------------------------------------
    TextureInfo dash;
    TextureInfo shield;
    TextureInfo shoot;

    //--------------------------------------------
    // Infomacion sobre estado: mele/rango
    //--------------------------------------------
    std::pair<TextureInfo, TextureInfo> state;

};