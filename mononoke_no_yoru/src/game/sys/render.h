#pragma once
#include "../../engine/render/facadeMan.hpp"
#include "../../engine/render/rendertypes.h"
#include "../utils/box.hpp"
#include "../types.hpp"
#include <cstdio>
#include <string>
#include <memory>
#include "debug.h"
#include "hud.h"
#include "iadebug.h"


struct RenderSystem {
    // Firma del sistema
    using SYSCMPs = MP::TypeList<CPhysics, CRender>;
    using SYSCMPs2 = MP::TypeList<CDialogue>;
    using SYSTAGs = MP::TypeList<>;

    RenderSystem();
    ~RenderSystem();
    void init(FacadeMan&) noexcept;
    void update(LevelManager&, FacadeMan&) noexcept;
    bool shouldCloseWindow(FacadeMan&) const noexcept;
private:
    // Declaraciones privadas
    DebugSystem debugger{};
    HUDSystem hud{};
    IADebugSystem iadebug{};

    // Metodos privados
    void initImGui() noexcept;
    void ImGui_prerender(FacadeMan&) const noexcept;
    void ImGui_postrender() const noexcept;

    void updateCameraPos(FacadeMan&, CCam const&) noexcept;
    void drawLife(const int, const int, FacadeMan&) noexcept;
    void drawMana(const float, const float, const float, FacadeMan&) noexcept;
    void drawCollider(CCollider const&, FacadeMan&)  noexcept;
    void drawKeys(CInventory const&, FacadeMan&) noexcept;

    float calcDistance(float const& x1, float const& y1, float const& x2, float const& y2) const;

    ModelInfo cubo{};
    ModelInfo esfera{};
    ModelInfo capsula{};
    ModelInfo rectangulo{};
    TextureInfo fondoDialogo{};
};
