#include "hud.h"
#include <imgui/src/imgui.h>
#include <imgui/src/imgui_impl_opengl3.h>
#include <imgui/src/imgui_impl_glfw.h>

constexpr int LIFE_BAR_WIDTH{1600/3 - 20};
constexpr int LIFE_BAR_HEIGHT{900/3 - 20};
constexpr int LIFE_BAR_X{-20};
constexpr int LIFE_BAR_Y{-20};
constexpr int BAR_MARGIN_X{100};
constexpr int STATE_MARGIN_X{-150};

void HUDSystem::init(FacadeMan& FM) noexcept {
    //--------------------------------------------
    // Carga HUD barra de vida/mana
    //--------------------------------------------
    vida = FM.getFacade()->loadTexture("assets/hud/vida.png");
    barra_vida = FM.getFacade()->loadTexture("assets/hud/barra_vida.png");
    mana = FM.getFacade()->loadTexture("assets/hud/mana.png");
    barra_mana = FM.getFacade()->loadTexture("assets/hud/barra_mana.png");
    barra_mana_regen = FM.getFacade()->loadTexture("assets/hud/barra_mana_regen.png");
    //--------------------------------------------
    // Carga HUD coldowns visuales
    //--------------------------------------------
    dash = FM.getFacade()->loadTexture("assets/hud/dash.png");
    shield = FM.getFacade()->loadTexture("assets/hud/escudo.png");
    shoot = FM.getFacade()->loadTexture("assets/hud/range.png");

    //--------------------------------------------
    // Carga HUD display melee/range
    //--------------------------------------------
    state.first = FM.getFacade()->loadTexture("assets/hud/melee.png");
    state.second = FM.getFacade()->loadTexture("assets/hud/distancia.png");
    //--------------------------------------------
    // Carga la fuente que usaremos en el HUD
    //--------------------------------------------
    ImFont* defaultFont = ImGui::GetIO().Fonts->AddFontDefault(); // fuente pequeña
    font = ImGui::GetIO().Fonts->AddFontFromFileTTF("assets/fonts/Oswald.ttf", 40.0f);
    ImGui::GetIO().FontDefault = defaultFont;
    
}

void HUDSystem::drawLife(const int current, const int max) noexcept {
    // Escalado relativo a una resolución base (por ejemplo, 1920x1080)
    ImVec2 screen = ImGui::GetIO().DisplaySize;
    float scale = screen.y / 1080.0f;  // Escalar según resolución

    // Posición y tamaño de la barra de vida
    ImVec2 life_pos = ImVec2(LIFE_BAR_X, LIFE_BAR_Y);
    ImVec2 life_size = ImVec2(LIFE_BAR_WIDTH * scale, LIFE_BAR_HEIGHT * scale);

    // Calculamos el porcentaje de vida
    float lifePercentage = static_cast<float>(current) / max;

    // Dibujar la imagen de la vida encima de la barra roja
    ImGui::GetBackgroundDrawList()->AddImage(
        (ImTextureID)barra_vida.glID_,
        ImVec2(BAR_MARGIN_X,life_pos.y),
        ImVec2(BAR_MARGIN_X + (life_size.x * lifePercentage), life_pos.y + life_size.y)
    );

    // Dibujar la imagen de la vida encima de la barra roja
    ImGui::GetBackgroundDrawList()->AddImage(
        (ImTextureID)vida.glID_,
        life_pos,
        ImVec2(life_pos.x + life_size.x, life_pos.y + life_size.y)
        
    );
}


void HUDSystem::drawMana(const float current, const float max, const float regen) noexcept {
    // Escalado relativo a una resolución base (por ejemplo, 1920x1080)
    ImVec2 screen = ImGui::GetIO().DisplaySize;
    float scale = screen.y / 1080.0f;  // Escalar según resolución

    // Posición y tamaño de la barra de mana
    ImVec2 mana_pos = ImVec2(LIFE_BAR_X, LIFE_BAR_Y + BAR_MARGIN_X  );
    ImVec2 mana_size = ImVec2(LIFE_BAR_WIDTH * scale, LIFE_BAR_HEIGHT * scale);

    // Calculamos el porcentaje de mana y regerneracion
    float manaPerent = static_cast<float>(current) / max;
    float manaregenPerent = static_cast<float>(regen) / max;


    // Dibujar el factor de regeneracion
    ImGui::GetBackgroundDrawList()->AddImage(
        (ImTextureID)barra_mana_regen.glID_,
        ImVec2(95,mana_pos.y),
        ImVec2(95 + (mana_size.x * manaPerent + mana_size.x * manaregenPerent), mana_pos.y + mana_size.y)
    );
    // Dibujar el manu actual
    ImGui::GetBackgroundDrawList()->AddImage(
        (ImTextureID)barra_mana.glID_,
        ImVec2(95,mana_pos.y),
        ImVec2(95 + (mana_size.x * manaPerent), mana_pos.y + mana_size.y)
    );

    // Dibujar la imagen del mana
    ImGui::GetBackgroundDrawList()->AddImage(
        (ImTextureID)mana.glID_,
        mana_pos,
        ImVec2(mana_pos.x + mana_size.x, mana_pos.y + mana_size.y)
        
    );
}


void drawRemainingTime(const float remainTime, ImVec2 posT, ImVec2 sizeT) noexcept {
    char cooldownText[32];
    snprintf(cooldownText, sizeof(cooldownText), "%.1f", remainTime);

    ImVec2 textSize = ImGui::CalcTextSize(cooldownText);
    ImVec2 textPos = ImVec2(
        posT.x + (sizeT.x - textSize.x) / 2,
        posT.y + (sizeT.y - textSize.y) / 2.2f
    );

    ImGui::GetBackgroundDrawList()->AddText(
        textPos,
        ImColor(0xc0, 0x00, 0x00),
        cooldownText
    );
}

void HUDSystem::drawColdDowns(const float dashcc, const float shieldcc, const float shootcc) noexcept {
    ImVec2 screen = ImGui::GetIO().DisplaySize;
    float scale = screen.y / 1080.0f;

    ImVec2 dash_pos = ImVec2(screen.x - screen.x / 4, screen.y / 1.6f);
    ImVec2 dash_size = ImVec2(LIFE_BAR_WIDTH * scale, LIFE_BAR_HEIGHT * scale);

    ImGui::PushFont(font);

    // DASH
    ImU32 dashTint = (dashcc > 0) ? IM_COL32(128, 128, 128, 255) : IM_COL32_WHITE;
    ImGui::GetBackgroundDrawList()->AddImage(
        (ImTextureID)dash.glID_,
        dash_pos,
        ImVec2(dash_pos.x + dash_size.x, dash_pos.y + dash_size.y),
        ImVec2(0, 0), ImVec2(1, 1),
        dashTint
    );
    if (dashcc > 0) drawRemainingTime(dashcc, dash_pos, dash_size);

    // SHIELD
    ImVec2 shield_pos = ImVec2(dash_pos.x + dash_size.x / 4 + 20, dash_pos.y);
    ImU32 shieldTint = (shieldcc > 0) ? IM_COL32(128, 128, 128, 255) : IM_COL32_WHITE;
    ImGui::GetBackgroundDrawList()->AddImage(
        (ImTextureID)shield.glID_,
        shield_pos,
        ImVec2(shield_pos.x + dash_size.x, shield_pos.y + dash_size.y),
        ImVec2(0, 0), ImVec2(1, 1),
        shieldTint
    );
    if (shieldcc > 0) drawRemainingTime(shieldcc, shield_pos, dash_size);

    // SHOOT
    ImVec2 shoot_pos = ImVec2(dash_pos.x + dash_size.x / 6, dash_pos.y + dash_size.y / 2 + 20);
    ImU32 shootTint = (shootcc > 0) ? IM_COL32(128, 128, 128, 255) : IM_COL32_WHITE;
    ImGui::GetBackgroundDrawList()->AddImage(
        (ImTextureID)shoot.glID_,
        shoot_pos,
        ImVec2(shoot_pos.x + dash_size.x, shoot_pos.y + dash_size.y),
        ImVec2(0, 0), ImVec2(1, 1),
        shootTint
    );
    if (shootcc > 0) drawRemainingTime(shootcc, shoot_pos, dash_size);

    ImGui::PopFont();
}

void HUDSystem::drawState(const Modes mode) noexcept {
    ImVec2 screen = ImGui::GetIO().DisplaySize;
    float scale = screen.y / 1080.0f;

    ImVec2 state_pos = ImVec2(STATE_MARGIN_X , screen.y / 1.6f);
    ImVec2 state_size = ImVec2(LIFE_BAR_WIDTH * scale, LIFE_BAR_HEIGHT * scale);

    auto id = mode == MELE ? state.first.glID_ : state.second.glID_;

    // Dibuja el estado actual

    ImGui::GetBackgroundDrawList()->AddImage(
        (ImTextureID)id,
        state_pos,
        ImVec2(state_pos.x + state_size.x, state_pos.y + state_size.y)
    );

}

void HUDSystem::update(LevelManager& LM) noexcept {
    auto const& pl = LM.getEntityByTag<TPlayer>();
    auto const& ch = LM.getComponent<CHealth>(pl);
    auto const& pmana = LM.getComponent<CMana>(pl);
    auto const& cd = LM.getComponent<CCooldown>(pl);
    auto const& mech = LM.getSinglentonCMP<CMechanic>();

    // Dibuja la barra de vida
    drawLife(ch.health, ch.hMax);

    // Dibuja la barra de mana
    drawMana(pmana.currentMana, pmana.maxMana, pmana.regenFactor);

    drawColdDowns(cd[CooldownType::Dash].timeRemaining, cd[CooldownType::Shield].timeRemaining, cd[CooldownType::Shoot].timeRemaining);

    drawState(mech.currentMode);

}