#include "debug.h"
#include <imgui/src/imgui.h>
#include <imgui/src/imgui_impl_opengl3.h>
#include <imgui/src/imgui_impl_glfw.h>

std::size_t
DebugSystem::getSelID() const noexcept { return m_selEntity; }

void DebugSystem::getPrevID(LevelManager& LM) noexcept {
    if (m_selEntity <= 1) {
        m_selEntity = 1;
        return;
    }

    do {
        --m_selEntity;
    } while (m_selEntity >= 1 && !LM.getEntityById(m_selEntity));
}

void DebugSystem::getNextID(LevelManager& LM) noexcept {
    auto maxID = LM.entitysCapacity();
    std::size_t startID = m_selEntity;

    while (++m_selEntity <= maxID) {
        if (LM.getEntityById(m_selEntity)) {
            return;
        }
    }

    // Si no encontró nada hacia adelante, intenta hacia atrás desde el punto original
    m_selEntity = startID;
    getPrevID(LM);
}

Entity& DebugSystem::ImGui_getSelectedEntity(LevelManager& LM) noexcept {
    auto e_opt = LM.getEntityById(m_selEntity);
    if (!e_opt) {
        getNextID(LM);
        e_opt = LM.getEntityById(m_selEntity); // volver a intentar
    }

    // Como esta función retorna una referencia, debemos asegurar que e_opt no sea nulo
    assert(e_opt && "No valid entity found in ImGui_getSelectedEntity()");
    return *e_opt;
}


template <typename CMP_T>
bool
DebugSystem::ImGui_componentButton(LevelManager& LM, Entity& e, const char* label) noexcept {
    auto hasCmp   { e.template hasComponent<CMP_T>() };
    auto wantsCmp { hasCmp };
    ImGui::Checkbox(label, &wantsCmp);
    if ( hasCmp != wantsCmp ) {
        if ( wantsCmp ) LM.template addComponent<CMP_T>(e);
        else            LM.template eraseComponent<CMP_T>(e);
    }
    return wantsCmp;
}

void
DebugSystem::ImGui_showAIComponent(LevelManager& LM, Entity& e) noexcept {
    if ( !ImGui_componentButton<AIComponent>(LM,e, "AIComponent") ) return;
    AIComponent& ai {LM.getComponent<AIComponent>(e)};

    if (ImGui::CollapsingHeader("AI Component")) {
        ImGui::BeginTable("AIComponent", 2, 0, ImVec2(300.0, 0.0));
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Arrival Radius ");
        ImGui::TableNextColumn();
        ImGui::InputFloat("##AR", &ai.arrivalRadius, 1.0f, 5.0f, "%.2f");
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Time 2 Arrive ");
        ImGui::TableNextColumn();
        ImGui::InputFloat("##T2A", &ai.time2arrive, 0.1f, 0.5f, "%.2f");
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Perception/sec ");
        ImGui::TableNextColumn();
        ImGui::InputFloat("##T2P", &ai.perception_time, 0.1f, 0.5f, "%.2f");
        ImGui::TableNextColumn();
        float timeToPerceive = (ai.perception_time - ai.accumulated_dt) / ai.perception_time;
        ImGui::ProgressBar(timeToPerceive);
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Behaviour     ");
        ImGui::TableNextColumn();
        int behitem { static_cast<int>(ai.behaviour)} ;
        ImGui::Combo("##Beh", &behitem, ai.SB_names.data(), ai.SB_names.size());
        if (behitem >= 0 && behitem < static_cast<int>(ai.SB_names.size()))
            ai.behaviour = static_cast<SB>(behitem);
        //--------------------------------------------------------------------------------------
        ImGui::EndTable();
    }
}

void
DebugSystem::ImGui_showPHYComponent(LevelManager& LM, Entity& e) noexcept {
    if ( !e.hasComponent<CPhysics>() ) return;
        CPhysics& phy {LM.getComponent<CPhysics>(e)};

    if (ImGui::CollapsingHeader("PHY Component")) {
        ImGui::BeginTable("CPhysics", 4, 0, ImVec2(350.0, 0.0));
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Position ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f); // Tamaño fijo para los campos de entrada
        ImGui::InputFloat("##PX", &phy.position.x(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##PY", &phy.position.y(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##PZ", &phy.position.z(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Velocity ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f); // Tamaño fijo para los campos de entrada
        ImGui::InputFloat("##VX", &phy.velocitys.x(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##VY", &phy.velocitys.y(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##VZ", &phy.velocitys.z(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("V_Linear ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##VL", &phy.v_linear, 5.f, 10.f, "%.1f");
        //--------------------------------------------------------------------------------------
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Max_VLin ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##MVL", &phy.KMaxVLin, 2.f, 10.f, "%.1f");
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Max_Vangular ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##MVA", &phy.KMaxVAng, 1.f, 10.f, "%.1f");
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("V_Angular ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##VA", &phy.v_angular, 5.f, 10.f, "%.1f");
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("A_Linear ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##AL", &phy.a_linear, 5.f, 10.f, "%.1f");
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("A_Angular ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##AA", &phy.a_angular, 5.f, 10.f, "%.1f");
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Orientation ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##OO", &phy.orientation, 5.f, 10.f, "%.1f");
        //--------------------------------------------------------------------------------------
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Checkbox("isGrounded", &phy.isGrounded);
        ImGui::EndTable();
    }
}

void
DebugSystem::ImGui_showVisionComponent(LevelManager& LM, Entity& e) noexcept {
    if ( !e.hasComponent<CPerception>() ) return;
    CPerception& vis {LM.getComponent<CPerception>(e)};

    if (ImGui::CollapsingHeader("Vision Component")) {
        ImGui::BeginTable("CPerception", 2, 0, ImVec2(300.0, 0.0));
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Radios Vision ");
        ImGui::TableNextColumn();
        ImGui::InputFloat("##RV", &vis.r, 1.0f, 5.0f, "%.2f");
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("FOV ");
        ImGui::TableNextColumn();
        ImGui::InputFloat("##FO", &vis.fov, 1.0f, 5.0f, "%.2f");
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Max Distance ");
        ImGui::TableNextColumn();
        ImGui::InputFloat("##MD", &vis.visionDistance, 1.0f, 5.0f, "%.2f");
        //--------------------------------------------------------------------------------------
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Tipo     ");
        ImGui::TableNextColumn();
        int behitem { static_cast<int>(vis.type)};
        ImGui::Combo("##TYP", &behitem, vis.VIS_names.data(), vis.VIS_names.size());
        if (behitem >= 0 && behitem < static_cast<int>(vis.VIS_names.size()))
            vis.type = static_cast<visionTypes>(behitem);
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Checkbox("Visto", &vis.seen);
        //--------------------------------------------------------------------------------------
        ImGui::EndTable();
    }
}

void
DebugSystem::ImGui_showColliderComponent(LevelManager& LM, Entity& e) noexcept {
    if ( !e.hasComponent<CCollider>() ) return;
    CCollider& cc {LM.getComponent<CCollider>(e)};

    if (ImGui::CollapsingHeader("Collider Component")) {
        ImGui::BeginTable("CCollider", 4, 0, ImVec2(350.0, 0.0));
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Offset ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f); // Tamaño fijo para los campos de entrada
        ImGui::InputFloat("##CX", &cc.offset.x(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##CY", &cc.offset.y(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##CZ", &cc.offset.z(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Dimension ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f); // Tamaño fijo para los campos de entrada
        ImGui::InputFloat("##SX", &cc.size.x(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##SY", &cc.size.y(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##SZ", &cc.size.z(), 5.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Radius ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##RA", &cc.radius, 1.0f, 5.0f, "%.2f");
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("Height ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##HI", &cc.height, 1.0f, 5.0f, "%.2f");
        //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Checkbox("Debbug", &cc.debbug);
        ImGui::EndTable();

    }
}

void
DebugSystem::ImGui_showComponentData(LevelManager& LM, Entity& e) noexcept {
    // Añadir los componentes que se quieran trackear
    ImGui_componentButton<    CRender>(LM,e, "RenderComponent");
    ImGui_componentButton<   CPhysics>(LM,e, "PhysicsComponent");
    ImGui_componentButton<   CPerception>(LM,e, "VisionComponent");
    ImGui_componentButton<   CCollider>(LM,e, "ColliderComponent");
    
    // Mostar el component de IA
    ImGui_showAIComponent(LM,e);
    // Mostar el component de Fisicas
    ImGui_showPHYComponent(LM,e);
    // Mostar el component de Vision
    ImGui_showVisionComponent(LM,e);
    // Mostar el component de Collider
    ImGui_showColliderComponent(LM,e);
}

void
DebugSystem::ImGui_showSelectedEntityData(LevelManager& LM) noexcept {
    // Get Selected Enity
    Entity* entity = &ImGui_getSelectedEntity(LM);
    if (!entity) return;

    // Show Entity Data
    ImGui::Begin("Enity Viewer");
    if ( ImGui::Button("Clone") ) { LM.addEntity2Clone(entity->getID()); }
    ImGui::SameLine();
    if ( ImGui::Button("Destroy") ) { LM.addEntity2Delete(entity->getID()); }
        //Marcar la entidad para destruir
    ImGui::Text("EID: %li", entity->getID());
    ImGui::SameLine(); if( ImGui::Button("-") ) {getPrevID(LM);}
    ImGui::SameLine(); if( ImGui::Button("+") ) {getNextID(LM);}
    ImGui_showComponentData(LM, *entity);
    ImGui::End();

}

void 
DebugSystem::ImGui_showSinglentonCMP(CVca& vca) noexcept {
    ImGui::Begin("Volume Control");
    //---------------------------------------------------------
    ImGui::Text("Game VCA     "); ImGui::SameLine();
    ImGui::SliderFloat("##I12", &vca.gameVCA, 0, 1,"%.2f");
    //---------------------------------------------------------
    ImGui::Text("Ambient VCA  "); ImGui::SameLine();
    ImGui::SliderFloat("##I13", &vca.ambienceVCA, 0, 1,"%.2f");
    //---------------------------------------------------------
    ImGui::Text("Voices VCA   "); ImGui::SameLine();
    ImGui::SliderFloat("##I14", &vca.voicesVCA, 0, 1,"%.2f");
    //---------------------------------------------------------
    ImGui::Text("SFX VCA      "); ImGui::SameLine();
    ImGui::SliderFloat("##I15", &vca.SFXVCA, 0, 1,"%.2f");
    //---------------------------------------------------------
    ImGui::Text("Music VCA    "); ImGui::SameLine();
    ImGui::SliderFloat("##I16", &vca.musicVCA, 0, 1,"%.2f");
    //---------------------------------------------------------
    ImGui::End();

}

void 
DebugSystem::ImGui_showSinglentonCMP(CCam& cam) noexcept {
    ImGui::Begin("Camera Control");
    //---------------------------------------------------------
    ImGui::Text("Camera height     "); ImGui::SameLine();
    ImGui::SliderFloat("##I12", &cam.height, 0, 100,"%.2f");
    //---------------------------------------------------------
    ImGui::Text("Camera zoom  "); ImGui::SameLine();
    ImGui::SliderFloat("##I13", &cam.zoom, 0, 100,"%.2f");
    //--------------------------------------------------------------------------------------
    if( ImGui::BeginTable("Cam", 4, 0, ImVec2(350.0, 0.0)) ) {
    //--------------------------------------------------------------------------------------
        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::Text("UP ");
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f); // Tamaño fijo para los campos de entrada
        ImGui::InputFloat("##PX", &cam.up.x(), 1.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##PY", &cam.up.y(), 1.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        ImGui::TableNextColumn();
        ImGui::PushItemWidth(80.0f);
        ImGui::InputFloat("##PZ", &cam.up.z(), 1.0f, 10.0f, "%.1f");
        ImGui::PopItemWidth();
        ImGui::EndTable();
    }
    /*
    */
   //---------------------------------------------------------
    ImGui::End();

}

void
DebugSystem::ImGui_renderUI(LevelManager& LM, DebugBoardComponent& dbInfo, FacadeMan& FM) noexcept {
    updateImGuiInputs(FM);
   { // DEBUG WINDOW

    ImGui::Begin("Debug Window");
    if ( ImGui::CollapsingHeader("Execution") ) {
            ImGui::Checkbox("Pause", &dbInfo.pause);
            ImGui::Text("MaxFPS  "); ImGui::SameLine();
            ImGui::InputInt("##I1", &dbInfo.fps, 1, 5);
            dbInfo.fps = std::clamp(dbInfo.fps, 1, 100);
            FM.getFacade()->setTargetFPS(dbInfo.fps);
            ImGui::Text("Current FPS: %i ", FM.getFacade()->getFPS());

    }
    ImGui::Checkbox("Debug IA BT", &dbInfo.showDebugCross);
    if (ImGui::Checkbox("Show Colliders", &dbInfo.showColliders) ) {
        LM.foreachCMP<CCollider>([&dbInfo](CCollider& cc) {
            cc.debbug = dbInfo.showColliders;
        });
    }     
    

    ImGui::End();
   }
   ImGui_showSelectedEntityData(LM);
   ImGui_showSinglentonCMP(LM.getSinglentonCMP<CVca>());
   ImGui_showSinglentonCMP(LM.getSinglentonCMP<CCam>());
}



void
DebugSystem::updateImGuiInputs(FacadeMan& FM) const noexcept {
    ImGuiIO& io = ImGui::GetIO();
    
    // Actualizar estado del mouse
    io.MousePos = ImVec2((float)FM.getFacade()->getMouseX(), (float)FM.getFacade()->getMouseY());
    io.MouseDown[0] = FM.getFacade()->isMButtonPressed(static_cast<int>(Mouse::MOUSE_BUTTON_LEFT));
    io.MouseDown[1] = FM.getFacade()->isMButtonPressed(static_cast<int>(Mouse::MOUSE_BUTTON_RIGHT));
    // Actualizar estado del teclado
    io.WantCaptureKeyboard = true; 

    io.KeyCtrl = FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_LEFT_CONTROL)) || FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_RIGHT_CONTROL));
    io.KeyShift = FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_LEFT_SHIFT)) || FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_RIGHT_SHIFT));
    io.KeyAlt = FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_LEFT_ALT)) || FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_RIGHT_ALT));
    io.KeySuper = FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_LEFT_SUPER)) || FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_RIGHT_SUPER));
}

void
DebugSystem::update(LevelManager& LM, FacadeMan& FM) { ImGui_renderUI(LM,LM.getSinglentonCMP<DebugBoardComponent>(), FM); }