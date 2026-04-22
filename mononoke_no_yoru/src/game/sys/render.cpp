#include "render.h"
#include <engine/render/raylibFacade.h>
#include <imgui/src/imgui.h>
#include <imgui/src/imgui_impl_opengl3.h>
#include <imgui/src/imgui_impl_glfw.h>

RenderSystem::RenderSystem() {
    // Inicializar ImGui
    initImGui();
}

RenderSystem::~RenderSystem() {
    // Limpiar ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui::DestroyContext();
}

void 
RenderSystem::initImGui() noexcept {
    // Configurar Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    // Estilo
    ImGui::StyleColorsDark();

    // Inicializar backend OpenGL
    const char* glsl_version = "#version 330";  // OpenGL 3.3
    ImGui_ImplOpenGL3_Init(glsl_version);
}

void
RenderSystem::ImGui_prerender(FacadeMan& FM) const noexcept {

    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2((float)FM.getFacade()->getScreenWidth(), (float)FM.getFacade()->getScreenHeight());
    // Iniciar frame de ImGui
    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();
}

void
RenderSystem::ImGui_postrender() const noexcept {
    // Renderizar contenido de ImGui
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void RenderSystem::init(FacadeMan & FM) noexcept
{
    FM.getFacade()->initCamera(vec3D<float>(0.f, 0.f, 3.f), vec3D<float>(0.f, 0.f, 0.f), vec3D<float>(0.f, 1.f, 0.f));
    FM.getFacade()->initShaders();
    FM.getFacade()->setTargetFPS(60);
    // Get cubo model
    auto mod = FM.getModelPath("cubo");
    auto text = FM.getTextPath("");
    // Load model and texture
    cubo = FM.getFacade()->getModel(mod,text);

    // Get esfera model
    mod = FM.getModelPath("esfera");
    text = FM.getTextPath("");
    // Load model and texture
    esfera = FM.getFacade()->getModel(mod,text);

    // Get capsule model
    mod = FM.getModelPath("capsule");
    text = FM.getTextPath("");
    // Load model and texture
    capsula = FM.getFacade()->getModel(mod,text);

    // Get plane model
    mod = FM.getModelPath("plane");
    text = FM.getTextPath("");
    // Load model and texture
    rectangulo = FM.getFacade()->getModel(mod,text);

    mod = FM.getModelPath("minitako");
    text = FM.getTextPath("minitako");

    auto init = FM.getFacade()->getModel(mod,text);

    fondoDialogo = FM.getFacade()->loadTexture("assets/hud/dialogor.PNG");

    // Init HUD
    hud.init(FM);
}

void 
RenderSystem::updateCameraPos(FacadeMan& FM, CCam const& cam) noexcept {
    FM.getFacade()->updateCamera(cam.position, cam.target, cam.up);
}

void
RenderSystem::drawLife(const int currentH, const int maxH, FacadeMan& FM) noexcept {
        //ModelInfo mod{};
        // Posición y tamaño de la barra
        const int barX = 10, barY = 10;
        const int barWidth = 200, barHeight = 20;

        // Calculamos el ancho de la barra de vida proporcionalmente
        float lifePercentage = static_cast<float>(currentH) / maxH;
        int lifeWidth = static_cast<int>(barWidth * lifePercentage);

        // Color según la vida
        std::array<int, 4> barColor = {230, 41, 55, 255};
        if (lifePercentage > 0.5f) barColor = { 0, 228, 48, 255 };
        else if (lifePercentage > 0.25f) barColor = { 253, 249, 0, 255 };

        // Dibuja la barra vacía (fondo gris)
        FM.getFacade()->drawObject(RenderObjectType::RECTANGLE_2D, rectangulo, vec3D<float>{barX, barY, 0}, vec3D<float>{barWidth, barHeight, 0}, vec3D<float>{0, 0, 0}, false, 80, 80, 80, 255);

        // Dibuja la barra de vida
        FM.getFacade()->drawObject(RenderObjectType::RECTANGLE_2D, rectangulo, vec3D<float>{barX, barY, 0}, vec3D<float>{static_cast<float>(lifeWidth), barHeight, 0}, vec3D<float>{0, 0, 0}, false, barColor[0], barColor[1], barColor[2], barColor[3]);

        // Dibuja el borde de la barra
        //FM.getFacade()->drawObject(RenderObjectType::RECTANGLE_2D,mod, vec3D<float>{barX, barY, 0}, vec3D<float>{barWidth, barHeight, 0}, vec3D<float>{0, 0, 0}, true, 0, 0, 0, 255);

        // Dibuja el texto con la vida actual
        char lifeText[16];
        snprintf(lifeText, sizeof(lifeText), "%d / %d", currentH, maxH);
        FM.getFacade()->drawText(lifeText, barX + 80, barY + 2, 16, 255, 255, 255, 255);

     
}

void RenderSystem::drawMana(const float currentM, const float maxM, const float regenM, FacadeMan& FM) noexcept {
    //ModelInfo mod{};
    // Posición y tamaño de la barra
    const int barX = 10, barY = 40;
    const int barWidth = 200, barHeight = 20;

    // Calculamos el ancho de la barra de mana proporcionalmente
    float manaPercentage = currentM / maxM;
    int manaWidth = static_cast<int>(barWidth * manaPercentage);

    // Si hay regeneración, calculamos su tamaño
    float regenPercentage = regenM / maxM;
    int regenWidth = static_cast<int>(barWidth * regenPercentage);

    // Asegurar que la barra de regeneración no exceda la barra total
    regenWidth = std::min(regenWidth, barWidth - manaWidth);

    // Colores
    std::array<int, 4> barColor = {0, 121, 241, 255};
    std::array<int, 4> regenColor = {102, 191, 255, 255};

    // Dibuja la barra vacía (fondo gris)
    FM.getFacade()->drawObject(RenderObjectType::RECTANGLE_2D, rectangulo, vec3D<float>{barX, barY, 0}, vec3D<float>{barWidth, barHeight, 0}, vec3D<float>{0, 0, 0}, false, 80, 80, 80, 255);

    // Dibuja la barra de mana actual
    FM.getFacade()->drawObject(RenderObjectType::RECTANGLE_2D, rectangulo, vec3D<float>{barX, barY, 0}, vec3D<float>{static_cast<float>(manaWidth), barHeight, 0}, vec3D<float>{0, 0, 0}, false, barColor[0], barColor[1], barColor[2], barColor[3]);

    // Dibuja la parte de regeneración solo si hay mana en regeneración
    if (regenM > 0) {
        FM.getFacade()->drawObject(RenderObjectType::RECTANGLE_2D, rectangulo, vec3D<float>{static_cast<float>( barX + manaWidth), barY, 0}, vec3D<float>{static_cast<float>(regenWidth), barHeight, 0}, vec3D<float>{0.f, 0.f, 0.f}, false, regenColor[0], regenColor[1], regenColor[2], regenColor[3]);
    }

    // Dibuja el borde de la barra
    //FM.getFacade()->drawObject(RenderObjectType::RECTANGLE_2D,mod, vec3D<float>{barX, barY, 0}, vec3D<float>{barWidth, barHeight, 0}, vec3D<float>{0, 0, 0}, true, 0, 0, 0, 255);

    // Dibuja el texto con el mana actual
    char manaText[16];
    snprintf(manaText, sizeof(manaText), "%.0f / %.0f", currentM, maxM);
    FM.getFacade()->drawText(manaText, barX + 80, barY + 2, 16, 255, 255, 255, 255);
}

void RenderSystem::drawCollider(CCollider const& cc, FacadeMan& FM)  noexcept {
    // Dibujar los colliders
    int r = cc.bug_color.x();
    int g = cc.bug_color.y();
    int b = cc.bug_color.z();

    if ( cc.type == CCollider::Type::AABB || cc.type == CCollider::Type::OBB)
        FM.getFacade()->drawObject(RenderObjectType::MODEL_3D,cubo, vec3D{cc.worldPosition.x(), cc.worldPosition.y(), cc.worldPosition.z()}, vec3D{cc.size.x(), cc.size.y(), cc.size.z()}, vec3D<float>{0, -cc.orientation * (180/std::numbers::pi), 0}, false, r, g, b, cc.alpha);
    else if ( cc.type == CCollider::Type::SPHERE)
        FM.getFacade()->drawObject(RenderObjectType::MODEL_3D,esfera, vec3D{cc.worldPosition.x(), cc.worldPosition.y(), cc.worldPosition.z()}, vec3D<float>{cc.radius, 0, 0}, vec3D<float>{0, 0, 0}, false, r, g, b, cc.alpha);
    else if ( cc.type == CCollider::Type::CAPSULE){
        FM.getFacade()->drawObject(RenderObjectType::MODEL_3D,capsula, vec3D{cc.worldPosition.x(), cc.worldPosition.y()  , cc.worldPosition.z()}, vec3D<float>{2*cc.radius, cc.height + 2*cc.radius , 2*cc.radius}, vec3D<float>{0, 0, 0}, false, r, g, b, cc.alpha);

    }
}

void RenderSystem::drawKeys(CInventory const &i, FacadeMan &FM) noexcept
{
    const int kX = 10, kY = 65;

    char buffer[32];  // Asegúrate de que sea lo suficientemente grande
    std::snprintf(buffer, sizeof(buffer), "keys x%d", i.numKeys);
    FM.getFacade()->drawText(buffer, kX, kY, 24, 200, 200, 200, 255);
}

float RenderSystem::calcDistance(float const &x1, float const &y1, float const &x2, float const &y2) const
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    return std::sqrt(dx * dx + dy * dy);
}

std::vector<vec3D<float>> calculateVisionConeVertices(const CPhysics& p, const CPerception& v) {
    std::vector<vec3D<float>> vertices;

    // Posición inicial del vértice en la posición del componente de física
    vec3D<float> origin = p.position;

    // Ángulo base del FOV en radianes
    float halfFOVRadians = v.fov * (std::numbers::pi / 180.0f) / 2.0f;

    // Dirección principal del cono (a partir de la orientación del componente de física)
    float orientation = p.orientation;

    // Direcciones para los bordes del cono (calculamos en sentido contrario a la orientación del enemigo)
    float leftAngle = orientation - halfFOVRadians;
    float rightAngle = orientation + halfFOVRadians;

    // Vértice central (punta del cono) (esto ya estaba bien)
    vec3D<float> directionCenter(
        std::cos(orientation) * v.visionDistance,
        0,
        std::sin(orientation) * v.visionDistance
    );

    // Vértices de los bordes
    vec3D<float> directionLeft(
        std::cos(leftAngle) * v.visionDistance,
        0,
        std::sin(leftAngle) * v.visionDistance
    );

    vec3D<float> directionRight(
        std::cos(rightAngle) * v.visionDistance,
        0,
        std::sin(rightAngle) * v.visionDistance
    );

    // Añadir los vértices del triángulo: origen + los dos vértices del cono
    vertices.push_back(origin);                        // Vértice base
    vertices.push_back(origin + directionLeft);        // Vértice izquierdo
    vertices.push_back(origin + directionRight);       // Vértice derecho

    return vertices;
}

void 
RenderSystem::update(LevelManager& LM, FacadeMan& FM) noexcept {
    ModelInfo mod{};
    auto const& pl = LM.getEntityByTag<TPlayer>();
    auto const& ch = LM.getComponent<CHealth>(pl);
    auto const& pmana = LM.getComponent<CMana>(pl);
    auto const& ci = LM.getComponent<CInventory>(pl);
    auto const& ppos = LM.getComponent<CPhysics>(pl).position;


    auto const& cc = LM.getSinglentonCMP<CCam>();
    //auto const& d = LM.getComponent<CDialogue>(e);
    updateCameraPos(FM, cc);

    auto const& dbInfo= LM.getSinglentonCMP<DebugBoardComponent>(); 

    FM.getFacade()->initFrame();
    FM.getFacade()->go3D();

    //DEBUG_LOG("=================================");
    LM.foreach<SYSCMPs, SYSTAGs>([&](Entity& e, CPhysics const& p, CRender& r) {


        auto const dist = calcDistance(ppos.x(), ppos.z(), p.position.x(), p.position.z());

        if(e.hasComponent<CLight>()){
            auto& l = LM.getComponent<CLight>(e);
            if(dist < 500)
                FM.getFacade()->drawLight(r.type, r.modInfo, p.position, vec3D<float>(r.w, r.h, r.l), vec3D<float>{0, -p.orientation * (180/std::numbers::pi), 0}, l.r, l.g, l.b, l.strength);
        }else{
            //if(dist < 500)
                FM.getFacade()->drawObject(r.type,r.modInfo, p.position, vec3D<float>(r.w, r.h, r.l), vec3D<float>{0, -p.orientation * (180/std::numbers::pi), 0}, false, r.r, r.g, r.b, r.a);         
        }

        //---------------------------------------------------------------
        // Pintar los rangos de los enemigos
        //---------------------------------------------------------------
        if(e.hasComponent<CPerception>()){
            auto const& v = LM.getComponent<CPerception>(e);
            if(v.type == visionTypes::VISION_CONE){
                std::vector<vec3D<float>> vertices = calculateVisionConeVertices(p,v);
                vec3D v1 {vertices[0].x(), vertices[0].y(), vertices[0].z()};
                vec3D v2 {vertices[1].x(), vertices[1].y(), vertices[1].z()};
                vec3D v3 {vertices[2].x(), vertices[2].y(), vertices[2].z()};
                //FM.getFacade()->drawObject(RenderObjectType::LINE_3D,mod, v1, v2, vec3D<float>{0, 0, 0}, false, 230, 41, 55, 255);
                //FM.getFacade()->drawObject(RenderObjectType::LINE_3D,mod, v1, v3, vec3D<float>{0, 0, 0}, false, 230, 41, 55, 255);
                //FM.getFacade()->drawObject(RenderObjectType::LINE_3D,mod, v3, v2, vec3D<float>{0, 0, 0}, false, 230, 41, 55, 255);
            }
        }

        if (dbInfo.showDebugUI && debugger.getSelID() == e.getID()) {
            // Dibujar la marca de que esta seleccionado
            FM.getFacade()->drawObject(RenderObjectType::MODEL_3D, esfera, vec3D{p.position.x(),p.position.y()+10.f,p.position.z()}, vec3D<float>{2.f, 2.f, 2.f}, vec3D<float>{0, 0, 0}, false, 230, 41, 55, 255);
        }
        if (e.hasComponent<AIComponent>() && dbInfo.showDebugCross){
            auto const& ai = LM.getComponent<AIComponent>(e);
            //FM.getFacade()->drawObject(RenderObjectType::LINE_3D, p.position, vec3D{ai.tx,ai.ty,ai.tz}, vec3D<float>{0, 0, 0}, false, 230, 41, 55, 255);
        }
    });


        LM.foreachCMP<CCollider>([&FM,this](CCollider const& cc) {
            if ( cc.debbug ) drawCollider(cc, FM);

        });
    

    FM.getFacade()->go2D();

    //FM.getFacade()->drawObject(RenderObjectType::RECTANGLE_2D, vec3D<float>{100.f, 100.f, 0.f}, vec3D<float>{200.f, 100.f, 0.f}, vec3D<float>{0.f, 0.f, 0.f}, false, 255, 0, 255, 255);

    //FM.getFacade()->drawObject(RenderObjectType::CUBE_3D, pos2, {1, 1, 1}, {0, 0, 0}, false, 255, 0, 0, 255); 
    
    
    
    auto& m = LM.getSinglentonCMP<CMechanic>();
    auto& inv = LM.getComponent<CInventory>(pl);
    int coins = inv.numCoins;
    char text[32];  // Asegúrate de que sea lo suficientemente grande
    std::snprintf(text, sizeof(text), "Coins: %d", coins);
    FM.getFacade()->drawText(text, 50, 220, 32, 150, 115, 20, 255);
    
    //std::cout<<"Puede interactuar: "<<m.canInteract<<std::endl;
    // if(m.seenByChest || m.seenByLckdDoor || m.seenByNPC || m.seenBySwitch || m.seenBySign){
    //     //graphics->DrawRectangle(550.f, 380.f, 270.f, 30.f, 0, 0, 0, 255);
    //     FM.getFacade()->drawObject(RenderObjectType::RECTANGLE_2D, rectangulo, vec3D<float>{550.f, 380.f, 0.f}, vec3D<float>{270.f, 30.f, 0.f}, vec3D<float>{0, 0, 0},  false, 0, 0, 0, 255);
    //     FM.getFacade()->drawText("Press F to interact", 560.f, 382.f, 24, 255, 255, 255, 255);
    // }

    if(m.seenByChest){
        FM.getFacade()->drawText("Press F to open chest", 560.f, 382.f, 24, 255, 255, 255, 255);
    }

    if(m.seenByLckdDoor){
        FM.getFacade()->drawText("Press F to use key", 560.f, 382.f, 24, 255, 255, 255, 255);
    }

    if(m.seenByNPC || m.seenBySign){
        FM.getFacade()->drawText("Press F to interact", 560.f, 382.f, 24, 255, 255, 255, 255);
    }

    if(m.seenBySwitch){
        FM.getFacade()->drawText("Press F to activate", 560.f, 382.f, 24, 255, 255, 255, 255);
    }


    // Si esta activo debug de la IA, llamamos al update de la IADEBUG
    if (dbInfo.showDebugCross) iadebug.update(LM, FM);
        
    

    
    
    //---------------------------------------------------------------
    // Dibujar los diálogos
    //---------------------------------------------------------------
    
    // Un sistema con 2 foreach no está bien
    LM.foreach<SYSCMPs2, SYSTAGs>([&](Entity& e, CDialogue& d){
         
        if(!e.hasTag<TPlayer>()){
            if(d.dialogueOn){
                //FM.getFacade()->DrawRectangle(40, 640, 950, 80, 0, 0, 0, 255);
                //FM.getFacade()->drawObject(RenderObjectType::RECTANGLE_2D, rectangulo, vec3D<float>{300.f, 640.f, 0.f}, vec3D<float>{950.f, 80.f, 0.f}, vec3D<float>{0.f, 0.f, 0.f}, false, 0, 0, 0, 255);
                FM.getFacade()->drawTexture(fondoDialogo,250, 640, 0, 0, 0, 255);
                if(e.hasTag<TNPC>()){
                    FM.getFacade()->drawText(d.charName.c_str(), 310, 650, 30, 150, 115, 20, 255);
                }     
                FM.getFacade()->drawText(d.current->text.substr(0,d.current->charIndex).c_str(), 310, 700, 24, 0, 0, 0, 255);
                if(d.current->textCompleted && !d.current->options.empty()){
                    for(size_t i=0; i<d.current->options.size(); i++){
                        float oy = 640 - 50 * (d.current->options.size() - i);
                        //FM.getFacade()->DrawRectangle(575.f, oy, 430.f, 35, 150, 115, 20, 255);
                        if(d.current->selOption == i){
                            FM.getFacade()->drawText(d.current->options[i].text.c_str(), 1100, oy+5, 24, 150, 115, 20, 255);
                        }
                        else{
                            FM.getFacade()->drawText(d.current->options[i].text.c_str(), 1100, oy+5, 24, 255, 255, 255, 255);
                        }
                    }
                }
            }
        }

    });


    FM.getFacade()->drawAll();

    // Actualizar/renderizar ImGui
    ImGui_prerender(FM);
    hud.update(LM);
    if ( dbInfo.showDebugUI ) {
        debugger.update(LM, FM);
        iadebug.updateIAParamsDebug(LM);
    }
    ImGui_postrender();

    
    FM.getFacade()->endFrame();
}

bool RenderSystem::shouldCloseWindow(FacadeMan& FM) const noexcept{ return FM.getFacade()->gameShouldClose(); }
