#pragma once
#include "../utils/box.hpp"
#include "../types.hpp"
#include "../../engine/render/facadeMan.hpp"
#include <cstdio>
#include <string>


struct DebugSystem {

    using Key = Renderer::KeyboardKey;
    using Mouse = Renderer::MouseButton;

    void update(LevelManager&, FacadeMan&);
    std::size_t getSelID() const noexcept;
    
private:
    // Metodos privados
    Entity& ImGui_getSelectedEntity(LevelManager&) noexcept;
    template<typename>
    bool ImGui_componentButton(LevelManager&, Entity&, const char*) noexcept;
    void ImGui_showAIComponent(LevelManager&, Entity&) noexcept;
    void ImGui_showPHYComponent(LevelManager&, Entity&) noexcept;
    void ImGui_showVisionComponent(LevelManager&, Entity&) noexcept;
    void ImGui_showColliderComponent(LevelManager&, Entity&) noexcept;
    void ImGui_showComponentData(LevelManager&, Entity&) noexcept;
    void ImGui_showSelectedEntityData(LevelManager&) noexcept;
    void ImGui_showSinglentonCMP(CVca&) noexcept;
    void ImGui_showSinglentonCMP(CCam&) noexcept;
    void updateImGuiInputs(FacadeMan&) const noexcept;
    void ImGui_renderUI(LevelManager&, DebugBoardComponent&, FacadeMan&) noexcept;
    void getPrevID(LevelManager&) noexcept;
    void getNextID(LevelManager&) noexcept;

    // Variables privadas
    std::size_t m_selEntity {1};

};