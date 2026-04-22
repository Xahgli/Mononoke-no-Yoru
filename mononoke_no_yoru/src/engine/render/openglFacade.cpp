#include "openglFacade.h"

//#include "../../rendergl/src/resources/rmesh.h"
//#include "../../rendergl/src/resources/rtexture.h"

std::string OpenGLFacade::getMaterialPath(const std::string &p)
{
    const std::string objExt = ".obj";
    const std::string mtlExt = ".mtl";

    if (p.size() >= objExt.size() && p.compare(p.size() - objExt.size(), objExt.size(), objExt) == 0) {
        return p.substr(0, p.size() - objExt.size()) + mtlExt;
    }

    return std::string();
}

OpenGLFacade::OpenGLFacade() {}

OpenGLFacade::~OpenGLFacade() {
}

float OpenGLFacade::GetMouseCastRay(vec3D<float> posPlayer) {
    glm::vec3 pPos{posPlayer.x(), posPlayer.y(), posPlayer.z()};
    glm::vec2 mPos{getMouseX(), getMouseY()};

    glm::vec2 screenSize{getScreenWidth(), getScreenHeight()};

    float x{(2.0f * mPos.x) / screenSize.x - 1.0f};
    float y{1.0f - (2.0f * mPos.y) / screenSize.y};
    float z{1.0f};

    glm::vec3 ray_nds = glm::vec3(x, y, z);
    glm::vec4 ray_clip = glm::vec4(ray_nds.x, ray_nds.y, -1.0f, 1.0f);

    glm::mat4 proj = this->opengl.getProjection(); 
    glm::mat4 view = this->opengl.getView();

    glm::vec4 ray_eye = glm::inverse(proj) * ray_clip;
    ray_eye = glm::vec4(ray_eye.x, ray_eye.y, -1.0f, 0.0f);

    glm::vec3 ray_world = glm::vec3(glm::inverse(view) * ray_eye);
    ray_world = glm::normalize(ray_world);

    glm::vec3 ray_origin = this->opengl.getCameraPos();

    float t = (pPos.y - ray_origin.y) / ray_world.y;
    glm::vec3 intersection = ray_origin + ray_world * t;

    glm::vec3 dir = intersection - glm::vec3(pPos.x, pPos.y, pPos.z);

    float angle = atan2(dir.z, dir.x);

    return angle;
    // Vector3 player_pos = Vector3{pos.x(), pos.y(), pos.z()};
    // Vector2 mouse_pos = ::GetMousePosition();

    // Ray ray = ::GetScreenToWorldRay(mouse_pos, cam);

    // Vector2 bottomLeft = { 0, (float)GetScreenHeight() };
    // Vector3 min = ::GetScreenToWorldRay(bottomLeft, cam).position;
    // min.y = player_pos.y;

    // Vector2 upperRight = { (float)GetScreenWidth(), 0 };
    // Vector3 max = ::GetScreenToWorldRay(upperRight, cam).position;
    // max.y = player_pos.y;
    // BoundingBox box = { min, max };

    // RayCollision rayColl = ::GetRayCollisionBox(ray, box);

    // // Dirección desde el jugador hacia ese punto
    // Vector3 dir = Vector3Subtract(rayColl.point,player_pos);

    // // Ángulo en el plano XZ (para rotar sobre el eje Y)
    // float angle = atan2f(dir.z, dir.x);

    // return angle;

    //cojo la posicion del raton 2d

    //tansformo esa pos a 3d en funcion de la camara (sabiendo la dirección de la cámara)

    //hacer un plano a la altura del jugador

    //hacer el raycast del ratón e
}

void OpenGLFacade::initGame(int w, int h, const char* t){
    this->opengl.createWindow(w, h, t);
    this->opengl.initGlad();
    this->opengl.setViewport();
    this->opengl.setFPS(60);
    //this->opengl.initShader();
}

void OpenGLFacade::closeGame(){
    this->opengl.endGame();
}

std::pair<int,int> OpenGLFacade::getScreenSizes() {
    return {this->opengl.getWindowWidth(),  this->opengl.getWindowHeigth()};
}

bool OpenGLFacade::gameShouldClose(){
    this->opengl.shouldWindowClose();
}

void OpenGLFacade::initFrame(){
    this->opengl.freeLights();
    this->opengl.eliminaArbol();

    this->opengl.updateDeltaTime();
    this->opengl.clearWindow();
    //this->opengl.enableDepth();

    this->opengl.updateInput();

    this->opengl.extractFrustumPlanes();

    this->opengl.createTree();
    //this->opengl.creaArbol();
}

void OpenGLFacade::endFrame(){
    //this->opengl.calcLights();
    //this->opengl.drawAll();
    
    this->opengl.swapBuffers();
    this->opengl.pollEvents();

    // this->opengl.recorreArbol();
}

void OpenGLFacade::go3D(){
    this->opengl.enableDepth();
    this->opengl.goProjection();
}

void OpenGLFacade::go2D(){
    this->opengl.disableDepth();
    this->opengl.goOrtho();
}

float OpenGLFacade::getFrameTime(){
    return this->opengl.getDeltaTime();
}

void OpenGLFacade::setTargetFPS(int fps){
    this->opengl.setFPS(fps);
}

int OpenGLFacade::getFPS(){
    return this->opengl.getFPS();
}

int OpenGLFacade::getScreenWidth(){
    return this->opengl.getWindowWidth();
}

int OpenGLFacade::getScreenHeight(){
    return this->opengl.getWindowHeigth();
}

void OpenGLFacade::pollEvents()
{
    this->opengl.pollEvents();
}

bool OpenGLFacade::isKeyPressed(int key)
{
    return this->opengl.isKeyDown(key);
}

bool OpenGLFacade::isKeyReleased(int key){
    return this->opengl.isKeyReleased(key);
}

ModelInfo OpenGLFacade::getModel(std::string const& modelPath, std::string const& texturePath)  {

    auto model = this->opengl.getResourceMan().getResource<ResourceMesh>(modelPath); 
    
    std::string mtlPath = getMaterialPath(modelPath);
    auto mtl = this->opengl.getResourceMan().getResource<ResourceMaterial>(mtlPath);
    model->setMaterial(mtl);
    
    if(modelPath == "./assets/objects/models/plane.obj"){
        this->opengl.loadChars(modelPath);
    }


    auto tID{-1};
    if(texturePath != ""){
        auto texture = this->opengl.getResourceMan().getResource<ResourceTexture>(texturePath);
    
        if(texture->getID() != -1)
            tID = model->setTexture(texture);
    }
    
    return {nullptr, model, tID};
     
};

bool OpenGLFacade::isMButtonPressed(int button){
    return this->opengl.isMouseButtonDown(button);
}

bool OpenGLFacade::isMButtonReleased(int button){
    return this->opengl.isMouseButtonReleased(button);
}

int OpenGLFacade::getMouseX(){
    return this->opengl.getCursorPos(false);
}

int OpenGLFacade::getMouseY(){
    return this->opengl.getCursorPos(true);
}


void OpenGLFacade::initCamera(vec3D<float> pos, vec3D<float> target, vec3D<float> up){
    this->opengl.updateCam(glm::vec3{pos.x(), pos.y(), pos.z()}, glm::vec3{target.x(), target.y(), target.z()}, glm::vec3{up.x(), up.y(), up.z()});
}

void OpenGLFacade::updateCamera(vec3D<float> pos, vec3D<float> target, vec3D<float> up){
    this->opengl.updateCam(glm::vec3{pos.x(), pos.y(), pos.z()}, glm::vec3{target.x(), target.y(), target.z()}, glm::vec3{up.x(), up.y(), up.z()});
}


void OpenGLFacade::drawObject(RenderObjectType type, ModelInfo& mod, vec3D<float> pos, vec3D<float> dim, vec3D<float> rot, bool onlyLines, int r, int g, int b, int a){

    // vec3D dimR{dim.x(), dim.y(), dim.z()};
    // if(type != RenderObjectType::SPHERE_3D){
    //     dimR = {dimR.x() * 0.5, dimR.y() * 0.5, dimR.z() * 0.5};
    // }else{
    //     dimR = {dim.x(), dim.x(), dim.x()};
    // }

    if(type != RenderObjectType::LINE_3D){
        if(type == RenderObjectType::RECTANGLE_2D){
            vec3D posR{pos.x() + dim.x()/2, pos.y() + dim.y()/2, 0.f};
            this->opengl.insertMesh(type, mod, posR, dim, rot, r, g, b, a, ShaderType::SHADER2D);
        }else{
            // if(!mod.openglModel){
            //     std::cout << "efectivamente aqui no tenemos modelo\n";
            // }
            this->opengl.insertMesh(type, mod, pos, dim, rot, r, g, b, a, ShaderType::SHADER3D);
        }
    }
}

void OpenGLFacade::drawText(const char* text, int x, int y, int fontSize, int r, int g, int b, int a){
    this->opengl.insertText(text, x, y, fontSize, glm::vec4(r, g, b, a));
}

void OpenGLFacade::drawText(const char* text, vec3D<float> pos, int fontSize, int r, int g, int b, int a) {
    glm::vec3 pos3D{pos.x(), pos.y(), pos.z()};
    glm::vec2 pos2D = this->opengl.worldToScreen(pos3D);
    this->opengl.insertText(text, pos2D.x, pos2D.y, fontSize, glm::vec4(r, g, b, a));
}

void OpenGLFacade::drawLight(RenderObjectType type, ModelInfo &mod, vec3D<float> pos, vec3D<float> dim, vec3D<float> rot, float r, float g, float b, int a)
{
    this->opengl.insertMesh(type, mod, pos, dim, rot, r*255, g*255, b*255, 255, ShaderType::SHADERLIGHT);
    this->opengl.insertLight(pos, r, g, b, a);
}

void OpenGLFacade::drawAll(){
    this->opengl.calcLights();
    this->opengl.drawAll();
}

TextureInfo OpenGLFacade::loadTexture(const char* file)
{
    auto model = this->opengl.getResourceMan().getResource<ResourceMesh>("./assets/objects/models/plane.obj"); 
    auto tID{-1};
    auto glID{-1};

    if(file != ""){
        auto texture = this->opengl.getResourceMan().getResource<ResourceTexture>(file);
    
        if(texture->getID() != -1)
            tID = model->setTexture(texture);
            glID = texture->getID();
    }
    
    return {nullptr, model, tID, glID};
}

void OpenGLFacade::freeResources(){ this->opengl.freeSrc(); }

void OpenGLFacade::freeTextures(){ this->opengl.freeTexts(); }

void OpenGLFacade::freeModels(){ this->opengl.freeMshs(); }

void OpenGLFacade::drawTexture(TextureInfo& texture, int x, int y, int r, int g, int b, int a)
{
    this->opengl.insertTexture(texture, x, y, r, g, b, a);
}

void OpenGLFacade::initShaders(){
    this->opengl.initShader();
}


// void OpenGLFacade::unloadTexture(Texture2D*)
// {
// }

// std::unique_ptr<Image, ImageDeleter> OpenGLFacade::loadImageAnim(const char* file, int* frames)
// {
// }

// std::unique_ptr<Texture2D, Texture2DDeleter> OpenGLFacade::loadTextureFromImage(Image* img)
// {
// }

// void OpenGLFacade::unloadImage(Image* img)
// {
// }

// void OpenGLFacade::updateTexture(Texture2D* texture, Image* img, int currentFrame)
// {
// }

void OpenGLFacade::ToggleFullScreen(){
    this->opengl.toggleFullScreen();
}

void OpenGLFacade::loadTextures(ModelInfo& m, std::vector<std::string> const& name) {
    //TODO: añadir carga de texturas
}

vec3D<float> OpenGLFacade::GetWorldToScreen(vec3D<float> pos){
    // glm::vec3 vec{};
    // vec = this->opengl.getWorldToScreen(glm::vec3{pos.x(), pos.y(), pos.z()})
    // return vec3D<float>{vec.x, vec.y, vec.z};
}
