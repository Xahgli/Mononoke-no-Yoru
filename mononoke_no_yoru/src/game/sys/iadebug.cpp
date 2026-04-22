#include "iadebug.h"

#include <sstream> 

#include <imgui/src/imgui.h>
#include <imgui/src/imgui_impl_opengl3.h>
#include <imgui/src/imgui_impl_glfw.h>

void IADebugSystem::update(LevelManager& LM, FacadeMan& FM) noexcept {
    LM.foreach<SCMPS, STAGS>([&](Entity& , AIComponent const& ai, CCollider const& cc) {
        float y = cc.worldPosition.y() + cc.height + 10.f + cc.size.y() / 4;
        vec3D<float> pos{cc.worldPosition.x(), y, cc.worldPosition.z()};
        FM.getFacade()->drawText(ai.debug.action, pos, 24, ai.debug.r, ai.debug.g, ai.debug.b, ai.debug.a);
    });
}
bool IADebugSystem::isValidEntity(Entity& e) const noexcept {
    return e.hasTag<TTakoyaki>() || e.hasTag<TSpyder>();
}

std::optional<std::reference_wrapper<Entity>> IADebugSystem::findNextValid(LevelManager& LM, int start, int end, int step) noexcept {
    for (int i = start; i != end; i += step) {
        auto e_opt = LM.getEntityById(i);
        if (e_opt && isValidEntity(*e_opt)) {
            m_selEntity = i;
            return *e_opt;
        }
    }
    return std::nullopt;
}

void IADebugSystem::getPrevID(LevelManager& LM) noexcept {
    if (m_selEntity > 1) {
        findNextValid(LM, m_selEntity - 1, 0, -1);
    }
}

void IADebugSystem::getNextID(LevelManager& LM) noexcept {
    int maxID = LM.entitysCapacity();
    if (!findNextValid(LM, m_selEntity + 1, maxID + 1, 1)) {
        findNextValid(LM, m_selEntity - 1, 0, -1);
    }
}

Entity& IADebugSystem::getSelEntity(LevelManager& LM) {
    auto e_opt = LM.getEntityById(m_selEntity);
    if (!e_opt || !isValidEntity(*e_opt)) {
        getNextID(LM);
        e_opt = LM.getEntityById(m_selEntity);
        if (!e_opt || !isValidEntity(*e_opt)) {
            static Entity invalidEntity; // Return a static invalid entity as a fallback
            return invalidEntity;
        }
    }
    return *e_opt;
}



void IADebugSystem::updateIAParamsDebug(LevelManager& LM) noexcept {
    // Get Selected Enity
    Entity* entity = &getSelEntity(LM);
    if (!entity) return;
    auto& cam = LM.getSinglentonCMP<CCam>();
    auto& deb = LM.getSinglentonCMP<DebugBoardComponent>();

    // Show Entity Data
    ImGui::Begin("Edit AI Params");
    ImGui::Checkbox("Focus Target", &focus_ia);
    ImGui::SameLine();
    ImGui::Checkbox("Show IA BT", &deb.showDebugCross);
    ImGui::NewLine();   
    if (ImGui::Checkbox("Enable AI", &deb.enableAI)) {
        LM.foreachCMP<AIComponent>([&](AIComponent& ai) {
            ai.tactive = deb.enableAI;
        });
    }

    if ( focus_ia ) {
        cam.targetID = entity->getID();
    }else cam.targetID = LM.getEntityByTag<TPlayer>().getID();
    ImGui::Text("Entity ID: %zu", m_selEntity);
    ImGui::SameLine();
    if (ImGui::Button("-")) { getPrevID(LM); }
    ImGui::SameLine();
    if (ImGui::Button("+")) { getNextID(LM); }
    ImGui::NewLine();
    if (ImGui::CollapsingHeader("AI Component")) {

        if (entity->hasComponent<AIComponent>()) {
            auto& ai = LM.getComponent<AIComponent>(*entity);
            
            ImGui::Checkbox("Active", &ai.tactive);
            ImGui::SliderFloat("Target Distance", &ai.tdistance, 0.0f, 100.0f, "%.2f");
            
            ImGui::SeparatorText("Movement");
            ImGui::SliderFloat("Arrival Radius", &ai.arrivalRadius, 0.0f, 10.0f, "%.2f");
            ImGui::SliderFloat("Time to Arrive", &ai.time2arrive, 0.0f, 5.0f, "%.2f");
            
            ImGui::SeparatorText("Perception");
            ImGui::SliderFloat("Perception Time", &ai.perception_time, 0.01f, 1.0f, "%.2f");
            float timeToPerceive = (ai.perception_time - ai.accumulated_dt) / ai.perception_time;
            timeToPerceive = std::clamp(timeToPerceive, 0.0f, 1.0f);
            
            ImGui::Text("Perception Cooldown:");
            ImGui::ProgressBar(timeToPerceive, ImVec2(150, 20));  // ancho: 150, alto: 10 (ajustable)
            
            
            ImGui::SeparatorText("Distances");
            if (ImGui::SliderFloat("Safe Distance", &ai.safe_distance, 0.0f, 100.0f, "%.2f") ||
            ImGui::SliderFloat("Radio Distance", &ai.radio_distance, 0.0f, 100.0f, "%.2f")) {
                // Actualizamos los valores dependientes
                ai.max_distance = ai.safe_distance + ai.radio_distance;
                ai.min_distance = ai.safe_distance - ai.radio_distance;
            }
            
            ImGui::Text("Max Distance: %.2f", ai.max_distance);
            ImGui::Text("Min Distance: %.2f", ai.min_distance);
        }
    
    
        
    } 
    if (ImGui::CollapsingHeader("Stats")) {
        if (entity->hasComponent<CHealth>()) {
            auto& health = LM.getComponent<CHealth>(*entity);
        
            ImGui::SeparatorText("Health");
        
            // Barra de vida (con porcentaje)
            float lifeRatio = static_cast<float>(health.health) / std::max(1, health.hMax);
            ImGui::ProgressBar(lifeRatio, ImVec2(150, 10), "");
            ImGui::SameLine();
            ImGui::Text("%d / %d", health.health, health.hMax);
        
            int oldMaxHealth = health.hMax;

            // Slider para modificar vida máxima
            ImGui::SliderInt("Max Health", &health.hMax, 1, 200);
            
            // Si cambió la vida máxima, ajusta la vida actual para mantener el mismo porcentaje
            if (health.hMax != oldMaxHealth) {
                float porcentajeVida = static_cast<float>(health.health) / oldMaxHealth;
                health.health = static_cast<int>(porcentajeVida * health.hMax);
            
                // Asegurarse que la vida actual no supere la vida máxima
                if (health.health > health.hMax) {
                    health.health = health.hMax;
                }
            }
            
            // Slider para modificar la vida actual
            ImGui::SliderInt("Health", &health.health, 0, health.hMax);
            
        
            ImGui::BeginDisabled();
            ImGui::SliderInt("Incoming Damage", &health.damage, 0, 50);
            ImGui::EndDisabled();                
            ImGui::SliderInt("Healing", &health.healing, 0, 50);
            ImGui::SliderFloat("Damage Reduction", &health.damageReduction, 0.0f, 1.0f, "%.2f");
        }
        
    }
    if (ImGui::CollapsingHeader("Cooldown")) {
        if (entity && entity->hasComponent<CCooldown>()) {
            auto& cooldown = LM.getComponent<CCooldown>(*entity);
        
            struct CooldownEntry {
                CooldownType type;
                const char* label;
            };
        
            constexpr CooldownEntry entries[] = {
                { CooldownType::Bscattack, "Basic Attack" },
                { CooldownType::Shoot,     "Shoot" }
            };
        
            for (const auto& entry : entries) {
                auto& cd = cooldown[entry.type];
            
                ImGui::SeparatorText(entry.label);
            
                float progress = cd.cooldownTime > 0.0f ? (1.0f - cd.timeRemaining / cd.cooldownTime) : 1.0f;
                progress = std::clamp(progress, 0.0f, 1.0f);
            
                std::ostringstream oss;
                oss.precision(2);
                oss << std::fixed << (cd.cooldownTime - cd.timeRemaining) << "/" << cd.cooldownTime << "s";
            
                ImGui::ProgressBar(progress, ImVec2(200, 0), oss.str().c_str());
            
                ImGui::SliderFloat(("Cooldown Time##" + std::to_string(static_cast<int>(entry.type))).c_str(), &cd.cooldownTime, 0.0f, 10.0f, "%.2f s");
            
                if (ImGui::Button(("Reset Cooldown##" + std::to_string(static_cast<int>(entry.type))).c_str())) {
                    cd.reset();
                }
            
                ImGui::Spacing();
            }
        }
        
    }
    ImGui::End();
}