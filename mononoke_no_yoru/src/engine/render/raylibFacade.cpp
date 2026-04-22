#include "raylibFacade.h"
#include "raylib.h"
#include "rlgl.h"

#include "../../game/utils/routeMan.hpp"

void RaylibFacade::load_texture(Model* mod, std::string const& path) {
    auto text = ::LoadTexture(path.c_str());
    if ( !::IsTextureValid(text) ) return;

    auto* t = &textures_.emplace( path, text ).first->second;
    mod->materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = *t;

}

Model* RaylibFacade::load_model(std::string const& path) {
    auto mdl = ::LoadModel(path.c_str());
    if ( !::IsModelValid(mdl)) std::cout << "Error en modelo: " << path << "\n";
    return &models_.emplace( path, mdl ).first->second;
}

Texture2D* RaylibFacade::getTexture(std::string const& path ) {
    if ( !textures_.contains(path) ) loadTexture(path.c_str());
    
    return { &textures_[ path ] };
}

ModelInfo RaylibFacade::getModel(std::string const& path, std::string const& textP)  {
    if ( !models_.contains(path) ) {
        auto* model = load_model(path);
        load_texture(model, textP);
    }
    return { &models_[path], {} };
}

bool RaylibFacade::hasTexture(Model const& model) const {
    return model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture.id != 1;
}


RaylibFacade::RaylibFacade() {}

RaylibFacade::~RaylibFacade() {
    freeTextures();

    freeModels();
}

void RaylibFacade::freeResources() {
    freeTextures();
    freeModels();
}

void RaylibFacade::freeModels() {
    for (auto& model : models_) {
        ::UnloadModel(model.second);
    }
    models_.clear();
}

void RaylibFacade::freeTextures() {
    for (auto& text : textures_ ) {
        ::UnloadTexture(text.second);
    }
    textures_.clear();
}

void RaylibFacade::initGame(int w, int h, const char* t){
    ::InitWindow(w, h, t);
    ::SetTargetFPS(60);
    ::SetExitKey(KEY_NULL);
    // Desactiva la salida en consola
    SetTraceLogLevel(LOG_NONE);


}

void RaylibFacade::closeGame(){
    ::CloseWindow();
}

bool RaylibFacade::gameShouldClose(){
    return ::WindowShouldClose();
}

void RaylibFacade::initFrame(){
    ::BeginDrawing();
    ::ClearBackground(BLACK);
}

void RaylibFacade::endFrame(){
    ::EndDrawing();
}

void RaylibFacade::go3D(){
    ::BeginMode3D(cam);
}

void RaylibFacade::go2D(){
    ::EndMode3D();
}

float RaylibFacade::getFrameTime(){
    return ::GetFrameTime();
}

void RaylibFacade::setTargetFPS(int fps){
    ::SetTargetFPS(fps);
}

int RaylibFacade::getFPS(){
    return ::GetFPS();
}

int RaylibFacade::getScreenWidth(){
    return ::GetScreenWidth();
}

int RaylibFacade::getScreenHeight(){
    return ::GetScreenHeight();
}

void RaylibFacade::pollEvents()
{
}

bool RaylibFacade::isKeyPressed(int key)
{
    return ::IsKeyDown(key);
}

bool RaylibFacade::isKeyReleased(int key){
    return ::IsKeyReleased(key);
}

bool RaylibFacade::isMButtonPressed(int button){
    return ::IsMouseButtonDown(button);
}

bool RaylibFacade::isMButtonReleased(int button){
    return ::IsMouseButtonReleased(button);
}

int RaylibFacade::getMouseX(){
    return ::GetMouseX();
}

int RaylibFacade::getMouseY(){
    return ::GetMouseY();
}


void RaylibFacade::initCamera(vec3D<float> pos, vec3D<float> target, vec3D<float> up){
    cam.position = Vector3{pos.x(), pos.y(), pos.z()};
    cam.target = Vector3{target.x(), target.y(), target.z()};
    cam.up = Vector3{up.x(), up.y(), up.z()};
    cam.fovy = 75.0f;
    cam.projection = CAMERA_PERSPECTIVE;
}

void RaylibFacade::updateCamera(vec3D<float> pos, vec3D<float> target, vec3D<float> up) {
    // Actualiza la cámara con los nuevos valores
    cam.position = Vector3{pos.x(), pos.y(), pos.z()};
    cam.target = Vector3{target.x(), target.y(), target.z()};
    cam.up = Vector3{up.x(), up.y(), up.z()};
}

void RaylibFacade::drawObject(RenderObjectType type, ModelInfo& mod, vec3D<float> pos, vec3D<float> dim, vec3D<float> rot, bool onlyLines, int r, int g, int b, int a){
    Color color = Color{static_cast<unsigned char>(r), static_cast<unsigned char>(g), static_cast<unsigned char>(b), static_cast<unsigned char>(a)};
    
    switch (type) {
        case RenderObjectType::LINE_3D:
        {

            ::DrawLine3D(Vector3{pos.x(), pos.y(), pos.z()}, Vector3{dim.x(), dim.y(), dim.z()}, color);
            break;
        }
        case RenderObjectType::RECTANGLE_2D:
        {
            
            if(onlyLines){
                ::DrawRectangleLines(pos.x(), pos.y(), dim.x(), dim.y(), color);
            }else{
                ::DrawRectangle(pos.x(), pos.y(), dim.x(), dim.y(), color);
            }
            break;
        }
        case RenderObjectType::MODEL_3D:
        {

            Vector3 rotacion{};
            float angle{};
            if(rot.x() != 0){
                rotacion = {1, 0, 0};
                angle = rot.x();
            } else if(rot.y() != 0){
                rotacion = {0, 1, 0};
                angle = rot.y();
            } else if(rot.z() != 0){
                rotacion = {0, 0, 1};
                angle = rot.z();
            } 
            Vector3 dimR{dim.x(), dim.y(), dim.z()};
            auto* model = mod.raylibModel;

            assert(model != nullptr);

            if ( hasTexture(*model) )   ::DrawModelEx(*model, Vector3{pos.x(), pos.y(), pos.z()}, rotacion, angle, dimR, WHITE);
            else                        ::DrawModelEx(*model, Vector3{pos.x(), pos.y(), pos.z()}, rotacion, angle, dimR, color);
            break;
        }
        case RenderObjectType::CUBE_3D :
        {
            Vector3 rotacion{};
            float angle{};
            if(rot.x() != 0){
                rotacion = {1, 0, 0};
                angle = rot.x();
            } else if(rot.y() != 0){
                rotacion = {0, 1, 0};
                angle = rot.y();
            } else if(rot.z() != 0){
                rotacion = {0, 0, 1};
                angle = rot.z();
            } 
            Vector3 dimR{dim.x(), dim.y(), dim.z()};
            // Get player model
            auto mod = std::string("./assets/objects/models/cubo.obj");
            auto text = std::string("./assets/objects/textures/cubo.png");
            // Load model and texture
            auto modI = getModel(mod,text);
            auto* model = modI.raylibModel;
            assert(model != nullptr);

            if ( hasTexture(*model) )   ::DrawModelEx(*model, Vector3{pos.x(), pos.y(), pos.z()}, rotacion, angle, dimR, WHITE);
            else                        ::DrawModelEx(*model, Vector3{pos.x(), pos.y(), pos.z()}, rotacion, angle, dimR, color);
            break;
        }
            
        default:    
            break;
    }        





    
}

void RaylibFacade::drawText(const char* text, int x, int y, int fontSize, int r, int g, int b, int a){
    ::DrawText(text, x, y, fontSize, Color{static_cast<unsigned char>(r), static_cast<unsigned char>(g), static_cast<unsigned char>(b), static_cast<unsigned char>(a)});
}

void RaylibFacade::drawText(const char* text, vec3D<float> pos, int fontSize, int r, int g, int b, int a){
    ::DrawText(text, pos.x(), pos.y(), fontSize, Color{static_cast<unsigned char>(r), static_cast<unsigned char>(g), static_cast<unsigned char>(b), static_cast<unsigned char>(a)});
}

void RaylibFacade::drawLight(RenderObjectType type, ModelInfo &mod, vec3D<float> pos, vec3D<float> dim, vec3D<float> rot, float r, float g, float b, int a)
{
    //TODO: implementar si se necesita
}

void RaylibFacade::loadTextures(ModelInfo& mod, std::vector<std::string> const& paths)  {

    // Iterar sobre las rutas de texturas y asignarlas a los modelos
    for (size_t i = 0; i < paths.size(); ++i) {
        auto* text = getTexture(paths[i]);
        if ( !::IsTextureValid(*text) ) continue;
        mod.raylibModel->materials[i].maps[MATERIAL_MAP_DIFFUSE].texture = *text;
    }


}


TextureInfo RaylibFacade::loadTexture(const char* file) {
    auto [it, inserted] = textures_.emplace(file, ::LoadTexture(file));
    
    if (it->second.id == 0) {
        std::cerr << "Error: No se pudo cargar la textura " << file << std::endl;
        return {nullptr, nullptr};
    }

    return {&(it->second), {}};
}


void RaylibFacade::drawTexture(TextureInfo& tex, int x, int y, int r, int g, int b, int a){
    ::DrawTexture(*tex.raylibTexture, x, y, Color{static_cast<unsigned char>(r), static_cast<unsigned char>(g), static_cast<unsigned char>(b), static_cast<unsigned char>(a)});
}

void RaylibFacade::drawAll(){
    //TODO: meter implementacion si se necesita
}
void RaylibFacade::initShaders()
{
    //TODO: meter implementación si se necesita
}
// void RaylibFacade::unloadTexture(Texture2D* tex){
//     ::UnloadTexture(*tex);
// }

// std::unique_ptr<Image, ImageDeleter> RaylibFacade::loadImageAnim(const char* file, int* frames){
//     return std::unique_ptr<Image, ImageDeleter>(new Image(LoadImageAnim(file, frames)));

// }

// std::unique_ptr<Texture2D, Texture2DDeleter> RaylibFacade::loadTextureFromImage(Image* img){
//     return std::unique_ptr<Texture, Texture2DDeleter>(new Texture2D(LoadTextureFromImage(*img)));
// }

// void RaylibFacade::unloadImage(Image* img){
//     ::UnloadImage(*img);
// }

// void RaylibFacade::updateTexture(Texture2D* texture, Image* img, int cf){
//     ::UpdateTexture(*texture, ((Color *)img->data) + (cf * img->width * img->height));
// }

std::pair<int,int> RaylibFacade::getScreenSizes() {
    return { ::GetScreenWidth(), ::GetScreenHeight() };
}

void RaylibFacade::ToggleFullScreen() { ::ToggleFullscreen(); }

vec3D<float> RaylibFacade::GetWorldToScreen(vec3D<float> pos) {
    Vector2 screenPos = ::GetWorldToScreen(Vector3{pos.x(), pos.y(), pos.z()}, cam);
    return vec3D<float>{screenPos.x, screenPos.y, 0};
}

/**
 * @brief Calcula el ángulo de dirección en el plano XZ desde la posición del jugador hacia el punto
 *        donde un rayo proyectado desde la posición del mouse intersecta con una caja delimitadora.
 * 
 * @param pos La posición del jugador en el espacio 3D, representada como un vector (vec3D<float>).
 * @return float El ángulo en radianes en el plano XZ desde la posición del jugador hacia el punto
 *         de intersección del rayo con la caja delimitadora.
 * 
 * @details
 * - La función utiliza la posición del mouse en pantalla para proyectar un rayo en el mundo 3D.
 * - Se define una caja delimitadora (BoundingBox) en el plano horizontal (Y constante) que abarca
 *   toda la pantalla.
 * - Se calcula el punto de intersección del rayo con la caja delimitadora.
 * - Finalmente, se calcula el ángulo en el plano XZ entre la posición del jugador y el punto de
 *   intersección.
 */
float RaylibFacade::GetMouseCastRay(vec3D<float> pos) {
    Vector3 player_pos = Vector3{pos.x(), pos.y(), pos.z()};
    Vector2 mouse_pos = ::GetMousePosition();

    Ray ray = ::GetScreenToWorldRay(mouse_pos, cam);

    Vector2 bottomLeft = { 0, (float)GetScreenHeight() };
    Vector3 min = ::GetScreenToWorldRay(bottomLeft, cam).position;
    min.y = player_pos.y;

    Vector2 upperRight = { (float)GetScreenWidth(), 0 };
    Vector3 max = ::GetScreenToWorldRay(upperRight, cam).position;
    max.y = player_pos.y;
    BoundingBox box = { min, max };

    RayCollision rayColl = ::GetRayCollisionBox(ray, box);

    // Dirección desde el jugador hacia ese punto
    Vector3 dir = Vector3Subtract(rayColl.point,player_pos);

    // Ángulo en el plano XZ (para rotar sobre el eje Y)
    float angle = atan2f(dir.z, dir.x);

    return angle;

    

}

