#include "rendererOpengl.h"

#include <chrono>
#include <thread>

#include "../src/game/types.hpp"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

unsigned char RendererOpenGL::currentKeyState[MAX_KEYS] = {0};
unsigned char RendererOpenGL::previousKeyState[MAX_KEYS] = {0};

unsigned char RendererOpenGL::currentMouseState[MAX_BUTTONS] = {0};
unsigned char RendererOpenGL::previousMouseState[MAX_BUTTONS] = {0};

RendererOpenGL::RendererOpenGL()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    #ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif
}

RendererOpenGL::~RendererOpenGL()
{
}

void RendererOpenGL::KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    if (key >= 0 && key < 512) {
        if (action == GLFW_PRESS) currentKeyState[key] = 1;
        if (action == GLFW_RELEASE) currentKeyState[key] = 0;
    }
}

void RendererOpenGL::MouseButtonCallback(GLFWwindow *window, int button, int action, int mods)
{
    if (button >= 0 && button < 8) {
        if (action == GLFW_PRESS) currentMouseState[button] = 1;
        if (action == GLFW_RELEASE) currentMouseState[button] = 0;
    }
}

void RendererOpenGL::updateInput()
{
    memcpy(previousKeyState, currentKeyState, 512);
    memcpy(previousMouseState, currentMouseState, 8);
}

void RendererOpenGL::framebuffer_size_callback(GLFWwindow* wndw, int w, int h)
{
    glViewport(0, 0, w, h);
}

void RendererOpenGL::createWindow(int w, int h, const char *t)
{
    wWidth  = w;
    wHeight = h;
    windowedWidth = wWidth;
    windowedHeight = wHeight;
    wName   = t;

    //TODO: debug
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);

    this->window = glfwCreateWindow(wWidth, wHeight, wName, NULL, NULL);
    if (this->window == nullptr)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        std::exit(-1);
    }
    glfwMakeContextCurrent(this->window);
    glfwSetFramebufferSizeCallback(this->window, framebuffer_size_callback);
    glfwSetKeyCallback(this->window, KeyCallback);
    glfwSetMouseButtonCallback(window, MouseButtonCallback);

    glfwFocusWindow(window);

    glfwSwapInterval(0);
}

//TODO: debug
void GLAPIENTRY RendererOpenGL::MessageCallback(GLenum source,
                                GLenum type,
                                GLuint id,
                                GLenum severity,
                                GLsizei length,
                                const GLchar* message,
                                const void* userParam)
{
    std::cerr << "[OpenGL Debug] ";

    if (type == GL_DEBUG_TYPE_ERROR)
    std::cerr << "** ERROR ** ";

    std::cerr << "Severity: " << severity
    << " | Type: " << type
    << " | Message: " << message << std::endl;
}

void RendererOpenGL::initGlad()
{
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        std::exit(-1);
    }

    std::cout << "GLAD initialized successfully!" << std::endl;

    //TODO: debug
    // Habilitar el contexto de depuración si está disponible
    int flags;
    glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
    if (flags & GL_CONTEXT_FLAG_DEBUG_BIT)
    {
        //std::cout << "Habilitando depuración de OpenGL..." << std::endl;
        DEBUG_LOG("Habilitando depuración de OpenGL...");
        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        glDebugMessageCallback(MessageCallback, nullptr);
        //glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    //glDisable(GL_CULL_FACE);
}

void RendererOpenGL::setViewport()
{
    glViewport(0, 0, wWidth, wHeight); 
}

void RendererOpenGL::initShader()
{
    auto shader = resourceMan.getResource<ResourceShader>(SHADER3D);
    auto shader2 = resourceMan.getResource<ResourceShader>(SHADER2D);
}

float RendererOpenGL::getDeltaTime()
{
    return this->deltaTime;
}

void RendererOpenGL::updateDeltaTime()
{
    float frameDuration = 1.0f / this->fps;

    float currentFrame = glfwGetTime();
    float elapsedTime = currentFrame - this->lastFrameTime;

    if (elapsedTime < frameDuration) {
        float timeToWait = frameDuration - elapsedTime;

        if (timeToWait > 0.001f)
            std::this_thread::sleep_for(std::chrono::duration<float>(timeToWait - 0.0005f));

        while ((glfwGetTime() - this->lastFrameTime) < frameDuration) {}

        currentFrame = glfwGetTime();
        elapsedTime = currentFrame - this->lastFrameTime;
    }

    this->deltaTime = elapsedTime;
    this->lastFrameTime = currentFrame;

    // Calcular FPS reales
    if (this->deltaTime > 0.0001f)
        this->realfps = 1.0f / this->deltaTime;
    else
        this->realfps = 0.0f;
}

void RendererOpenGL::clearWindow()
{
    glClearColor(0.f, 0.f, 0.f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

int RendererOpenGL::getFPS()
{
    return this->realfps;
}

void RendererOpenGL::setFPS(const int nFPS)
{
    this->fps = nFPS;
}

void RendererOpenGL::swapBuffers()
{
    glfwSwapBuffers(this->window);
}

bool RendererOpenGL::isKeyDown(int key) { return currentKeyState[key]; }
bool RendererOpenGL::isKeyPressed(int key) { return currentKeyState[key] && !previousKeyState[key]; }
bool RendererOpenGL::isKeyReleased(int key) { return !currentKeyState[key] && previousKeyState[key]; }

bool RendererOpenGL::isMouseButtonDown(int button) { return currentMouseState[button]; }
bool RendererOpenGL::isMouseButtonPressed(int button) { return currentMouseState[button] && !previousMouseState[button]; }
bool RendererOpenGL::isMouseButtonReleased(int button) { return !currentMouseState[button] && previousMouseState[button]; }

void RendererOpenGL::pollEvents()
{
    glfwPollEvents(); 
}

void RendererOpenGL::endGame()
{
    glfwTerminate();
}

bool RendererOpenGL::shouldWindowClose()
{
    return glfwWindowShouldClose(this->window);
}

int RendererOpenGL::getWindowWidth()
{
    return this->wWidth;
}

int RendererOpenGL::getWindowHeigth()
{
    return this->wHeight;
}

float RendererOpenGL::getCursorPos(bool axis)
{
    double posx{}, posy{};
    glfwGetCursorPos(this->window, &posx, &posy);
    if(!axis){
        return static_cast<int>(posx);
    }else{
        return static_cast<int>(posy);
    }
}

void RendererOpenGL::updateCam(glm::vec3 pos, glm::vec3 tar, glm::vec3 up)
{
    resourceMan.getResource<ResourceShader>(SHADER3D)->setVec3("viewPos", pos);

    this->cam.setPos(pos);
    this->cam.setTarget(tar);
    this->cam.setUp(up);
}

void RendererOpenGL::eliminaArbol()
{
    sceneTree.clearTree();
}

void RendererOpenGL::createTree()
{
    this->sceneTree.createRootNode();
    auto a = this->resourceMan.getResource<ResourceChar>("a");
}

ResourceMan& RendererOpenGL::getResourceMan()
{
    return this->resourceMan;
}

void RendererOpenGL::insertMesh(RenderObjectType obj, ModelInfo model, vec3D<float> pos, vec3D<float> dim, vec3D<float> rot, int r, int g, int b, int a, ShaderType shader)
{
    glm::vec3 actualDim = model.openglModel->getDimensions();
    actualDim *= glm::vec3(dim.x(), dim.y(), dim.z());

    glm::vec3 posglm{pos.x(), pos.y(), pos.z()};
    glm::vec3 actualMin = posglm - actualDim / 2.f;
    glm::vec3 actualMax = posglm + actualDim / 2.f;

    if(this->isAABBinFrustum(actualMin, actualMax)){
        if(!model.openglModel)
            DEBUG_LOG("WARNING: Modelo inexistente.");
    
        std::shared_ptr<ResourceMesh> mesh = model.openglModel;  
        
        //metemos a la entidad esa mesh
        std::unique_ptr<TMesh> entity = std::make_unique<TMesh>();
        entity->setMesh(mesh);
        entity->setIdDraw(model.tID);
        
        if(shader == ShaderType::SHADER3D){
            mesh->setShader(resourceMan.getResource<ResourceShader>(SHADER3D));
            entity->set3d(true);
        }else if(shader == ShaderType::SHADER2D){
            mesh->setShader(resourceMan.getResource<ResourceShader>(SHADER2D));
            entity->set3d(false);
        }else if(shader == ShaderType::SHADERLIGHT){
            mesh->setShader(resourceMan.getResource<ResourceShader>(SHADER3D));
            entity->set3d(true);
            entity->setisLight(true);
        }
    
        entity->setColor(glm::vec4{r, g, b, a} / 255.0f);
    
        //metemos la entidad en el nodo
        auto* node = sceneTree.createNode();
        node->setEntity<TMesh>(std::move(entity));
        node->setPos(glm::vec3{pos.x(), pos.y(), pos.z()});
        node->setRot(glm::vec3{rot.x(), rot.y(), rot.z()});
        node->setScl(glm::vec3{dim.x(), dim.y(), dim.z()});
    
        this->sceneTree.appendToRoot(node);
    }
 }

 void RendererOpenGL::insertTexture(TextureInfo &tex, int x, int y, int r, int g, int b, int a)
 {
    std::shared_ptr<ResourceMesh> mesh = tex.openglModel;

    auto size = mesh->getTextureByID(tex.tID)->getSize();

    if(size.first == this->wWidth || size.first == this->windowedWidth){
        size.first = this->wWidth;
        size.second = this->wHeight;
    }

    std::unique_ptr<TMesh> entity = std::make_unique<TMesh>();
    entity->setMesh(mesh);
    entity->setIdDraw(tex.tID);

    mesh->setShader(resourceMan.getResource<ResourceShader>(SHADER2D));
    entity->set3d(false);

    entity->setColor(glm::vec4{r, g, b, a} / 255.0f);

    //metemos la entidad en el nodo
    auto* node = sceneTree.createNode();
    node->setEntity<TMesh>(std::move(entity));
    node->setPos(glm::vec3{x + size.first/2, y + size.second/2, 0.f});
    node->setRot(glm::vec3{0.f, 0.f, 0.f});
    node->setScl(glm::vec3{size.first, size.second, 1.f});

    this->sceneTree.appendToRoot(node);
 }

 void RendererOpenGL::insertLight(vec3D<float> pos, float r, float g, float b, int strength)
 {
    std::unique_ptr<TLight> light = std::make_unique<TLight>();

    light->setPos(glm::vec3{pos.x(), pos.y(), pos.z()});
    light->setColor(glm::vec3{r, g, b});
    light->setStrength(strength);

    // me guardo un puntero al unique ptr para preprocesar las luces
    TLight* weakPtr = light.get();
    this->lights.push_back(weakPtr);

    //insertamos la luz al arbol
    auto* node = sceneTree.createNode();
    node->setEntity<TLight>(std::move(light));
 }

 void RendererOpenGL::insertText(const char *text, int x, int y, int fontSize, glm::vec4 color)
 {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // cogemos el plano que ya tendra los chars cargados
    auto rect = this->resourceMan.getResource<ResourceMesh>("./assets/objects/models/plane.obj");
    rect->setShader(resourceMan.getResource<ResourceShader>(SHADER2D));

    // es 48 porque es el size por defecto
    float scale = fontSize / 48.f;

    int maxBearingY = 0;

    for (const char* p = text; *p != '\0'; p++) {
        char c = *p;
        auto charObj = rect->getChar(static_cast<int>(c));
        maxBearingY = std::max(maxBearingY, charObj->getBearing().y);
    }

    for(const char* p = text; *p != '\0'; p++){
        char c = *p;
        auto charObj = rect->getChar(static_cast<int>(c));

        auto size = charObj->getSize();
        auto bearing = charObj->getBearing();
        auto advance = charObj->getAdvance();

        float xpos = x + bearing.x * scale;
        float ypos = y + (maxBearingY - bearing.y) * scale;

        float w = size.x * scale;
        float h = size.y * scale;

        //DEBUG_LOG(c);
        std::unique_ptr<TMesh> entity = std::make_unique<TMesh>();
        entity->setMesh(rect);
        entity->setChar(true);

        entity->setIdDraw(static_cast<int>(c));

        entity->set3d(false);

        entity->setColor(color / 255.0f);

        auto* node = sceneTree.createNode();
        node->setEntity<TMesh>(std::move(entity));
        node->setPos(glm::vec3{(xpos + w/2.f), (ypos + h/2.f) + 1.5f, 0.f});
        node->setRot(glm::vec3{0.f, 0.f, 0.f});
        node->setScl(glm::vec3{w, h, 1.f});

        this->sceneTree.appendToRoot(node);

        x += (advance >> 6) * scale;
    }
 }

 glm::vec2 RendererOpenGL::worldToScreen(glm::vec3 worldPos)
 {
     glm::vec4 viewport = glm::vec4(0, 0, wWidth, wHeight);
     glm::vec3 screenPos = glm::project(worldPos, getView(), getProjection(), viewport);

     // Corrige el eje Y
     screenPos.y = viewport.w - screenPos.y;
     return glm::vec2(screenPos.x, screenPos.y);
 }
 

void RendererOpenGL::drawAll()
{
    sceneTree.run(); 
}

void RendererOpenGL::calcLights()
{
    auto sh = this->resourceMan.getResource<ResourceShader>(SHADER3D);
    sh->run();

    int maxLights = std::min(32, static_cast<int>(this->lights.size()));
    sh->setInt("numLights", maxLights);

    std::string start = "lights[";
    std::string number = "";

    for(int i = 0; i < maxLights; i++){
        auto l = this->lights.at(i);

        number = std::to_string(i);

        sh->setVec3(start + number + "].position", l->getPos());
        sh->setVec3(start + number + "].ambient", glm::vec3(0.2f));
        sh->setVec3(start + number + "].diffuse", l->getColor());
        sh->setVec3(start + number + "].specular", glm::vec3(1.f));

        glm::vec3 coeff = l->getCoeff();
        sh->setFloat(start + number + "].constant", coeff.x);
        sh->setFloat(start + number + "].linear", coeff.y);
        sh->setFloat(start + number + "].quadratic", coeff.z);
    }
}

void RendererOpenGL::freeLights()
{
    this->lights.clear();
}

void RendererOpenGL::goProjection()
{
    this->resourceMan.getResource<ResourceShader>(SHADER3D)->run();
    //auto p = glm::mat4(1.0f);
    proj = glm::perspective(glm::radians(75.0f), (float)wWidth / (float)wHeight, 0.1f, 200.0f);
    this->resourceMan.getResource<ResourceShader>(SHADER3D)->setMat4("projection", proj);
    resourceMan.getResource<ResourceShader>(SHADER3D)->setMat4("view", this->cam.getViewMatrix());
}

void RendererOpenGL::goOrtho()
{
    this->resourceMan.getResource<ResourceShader>(SHADER2D)->run();
    auto o = glm::mat4(1.0f);
    o = glm::ortho(0.0f, (float)wWidth, (float)wHeight, 0.0f, -1.0f, 1.0f);
    this->resourceMan.getResource<ResourceShader>(SHADER2D)->setMat4("projection", o);
    this->resourceMan.getResource<ResourceShader>(SHADER2D)->setMat4("view", glm::mat4(1.0f));
}

void RendererOpenGL::enableDepth()
{
    glEnable(GL_DEPTH_TEST);  
    glDepthFunc(GL_LESS); 
}

void RendererOpenGL::disableDepth()
{
    glDisable(GL_DEPTH_TEST);
}

glm::mat4 RendererOpenGL::getProjection()
{
    return this->proj;
}

glm::mat4 RendererOpenGL::getView()
{
    return this->cam.getViewMatrix();
}

glm::vec3 RendererOpenGL::getCameraPos()
{
    return this->cam.getPos();
}

void RendererOpenGL::loadChars(std::string const planePath)
{
    auto plane = this->resourceMan.getResource<ResourceMesh>(planePath);

    for (unsigned char c = 0; c < 128; c++){
        auto charObj = this->resourceMan.getResource<ResourceChar>(std::string(1, c));

        plane->addChar(charObj);
    }
}

void RendererOpenGL::freeSrc()
{
    this->resourceMan.freeAll();
}

void RendererOpenGL::freeMshs()
{
    this->resourceMan.freeMeshes();
}

void RendererOpenGL::freeTexts()
{
    this->resourceMan.freeTextures();
}

void RendererOpenGL::toggleFullScreen()
{
    fullscreen = !fullscreen;

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);

    if (fullscreen) {
        // Guarda tamaño anterior si quieres volver
        glfwGetWindowPos(window, &windowedPosX, &windowedPosY);
        glfwGetWindowSize(window, &windowedWidth, &windowedHeight);

        glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
        wWidth = mode->width;
        wHeight = mode->height;
    } else {
        // Vuelve a ventana
        glfwSetWindowMonitor(window, nullptr, windowedPosX, windowedPosY, windowedWidth, windowedHeight, 0);
        wWidth = windowedWidth;
        wHeight = windowedHeight;
    }

    // Actualiza viewport y proyección
    glViewport(0, 0, wWidth, wHeight);
}

void RendererOpenGL::extractFrustumPlanes()
{
    auto proj = glm::perspective(glm::radians(75.0f), (float)wWidth / (float)wHeight, 0.1f, 200.0f);
    auto view = this->cam.getViewMatrix();

    auto m = proj * view;

    // Left
    planes[0].normal.x = m[0][3] + m[0][0];
    planes[0].normal.y = m[1][3] + m[1][0];
    planes[0].normal.z = m[2][3] + m[2][0];
    planes[0].d        = m[3][3] + m[3][0];

    // Right
    planes[1].normal.x = m[0][3] - m[0][0];
    planes[1].normal.y = m[1][3] - m[1][0];
    planes[1].normal.z = m[2][3] - m[2][0];
    planes[1].d        = m[3][3] - m[3][0];

    // Bottom
    planes[2].normal.x = m[0][3] + m[0][1];
    planes[2].normal.y = m[1][3] + m[1][1];
    planes[2].normal.z = m[2][3] + m[2][1];
    planes[2].d        = m[3][3] + m[3][1];

    // Top
    planes[3].normal.x = m[0][3] - m[0][1];
    planes[3].normal.y = m[1][3] - m[1][1];
    planes[3].normal.z = m[2][3] - m[2][1];
    planes[3].d        = m[3][3] - m[3][1];

    // Near
    planes[4].normal.x = m[0][3] + m[0][2];
    planes[4].normal.y = m[1][3] + m[1][2];
    planes[4].normal.z = m[2][3] + m[2][2];
    planes[4].d        = m[3][3] + m[3][2];

    // Far
    planes[5].normal.x = m[0][3] - m[0][2];
    planes[5].normal.y = m[1][3] - m[1][2];
    planes[5].normal.z = m[2][3] - m[2][2];
    planes[5].d        = m[3][3] - m[3][2];

    // Normalize planes
    for (auto& plane : planes) {
        float length = glm::length(plane.normal);
        plane.normal /= length;
        plane.d /= length;
    }
}

bool RendererOpenGL::isAABBinFrustum(const glm::vec3 &min, const glm::vec3 &max) const
{
    for (const auto& plane : planes) {
        glm::vec3 p = min;
        if (plane.normal.x >= 0) p.x = max.x;
        if (plane.normal.y >= 0) p.y = max.y;
        if (plane.normal.z >= 0) p.z = max.z;

        if (plane.distanceToPoint(p) < 0)
            return false; // outside
    }
    return true;
}