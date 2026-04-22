#pragma once
#define GLFW_INCLUDE_NONE

//#include <glad/glad.h>
#include "../../../lib/glad/include/glad/glad.h"
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "camera.h"
#include "./sceneTree/scenetree.hpp"
#include "./resources/resourceman.hpp"

#include "../../engine/render/rendertypes.h"
#include "../../engine/render/renderer.hpp"

#include "./resources/rshader.h"
#include "./resources/rmesh.h"
#include "./resources/rchar.h"

#include "./sceneTree/entities/tmesh.h"
#include "./sceneTree/entities/tlight.h"

#include "../src/game/utils/vec3d.hpp"

#include <iostream>
#include <array>

constexpr int MAX_KEYS = 512;
constexpr int MAX_BUTTONS = 8;

constexpr const char* SHADER2D = "shader2d";
constexpr const char* SHADER3D = "shader3d";
constexpr const char* SHADERLIGHT = "shaderlight";

enum class ShaderType : int {
    SHADER3D = 0,
    SHADER2D,
    SHADERLIGHT
};

struct FrustumPlane {
    glm::vec3 normal{0.f};
    float d{0.f};

    float distanceToPoint(const glm::vec3& p) const {
        return glm::dot(normal, p) + d;
    }
};

struct RendererOpenGL {

    private:
    
    GLCamera cam;
    GLFWwindow* window;
    float deltaTime, lastFrameTime;
    int wWidth, wHeight;
    const char *wName;
    int fps, realfps;
    bool is3d{false};
    glm::mat4 proj{1.0f};
    bool fullscreen{false};

    std::array<FrustumPlane, 6> planes{};

    int windowedWidth{};
    int windowedHeight{};
    int windowedPosX{100};
    int windowedPosY{100};

    static unsigned char currentKeyState[MAX_KEYS];
    static unsigned char previousKeyState[MAX_KEYS];

    static unsigned char currentMouseState[MAX_BUTTONS];
    static unsigned char previousMouseState[MAX_BUTTONS];

    static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);

    //std::array<bool, 40> prevPressedKeys{};
    //std::array<bool, 2>  prevPressedMouse{};
    
    SceneTree sceneTree{};
    ResourceMan resourceMan{};
    
    std::vector<TLight*> lights{};
    
    public:    
    RendererOpenGL();
    ~RendererOpenGL();
    
    static void framebuffer_size_callback(GLFWwindow* , int , int );
    void createWindow(int w, int h, const char* t);
    void initGlad();
    void setViewport();
    void initShader();
    
    float getDeltaTime();
    void updateDeltaTime();
    void clearWindow();
    
    int getFPS();
    void setFPS(const int nFPS);
    
    void swapBuffers();
    bool isKeyDown(int key);
    bool isKeyPressed(int key);
    bool isKeyReleased(int key);

    bool isMouseButtonDown(int button);
    bool isMouseButtonPressed(int button);
    bool isMouseButtonReleased(int button);
    void pollEvents();
    
    void endGame();
    bool shouldWindowClose();
    
    int getWindowWidth();
    int getWindowHeigth();
    
    // bool isKeyActioned(const int k, const bool action); // true = pressed, false = released
    // bool isButtonActioned(const int b, const bool action);
    
    void updateInput();
    float getCursorPos(bool axis); // false = x, true = y
    
    void updateCam(glm::vec3, glm::vec3, glm::vec3);
    
    //int getKeyIndex(int i);
    
    //arbol de escena
    void eliminaArbol();
    void createTree();
    
    //funciones de dibujado
    ResourceMan& getResourceMan();
    void insertMesh(RenderObjectType, ModelInfo, vec3D<float> pos, vec3D<float> dim, vec3D<float> rot, int r, int g, int b, int a, ShaderType shader);
    void insertTexture(TextureInfo&, int x, int y, int r, int g, int b, int a);
    void insertLight(vec3D<float> pos, float r, float g, float b, int strength);
    void insertText(const char* text, int x, int y, int fontSize, glm::vec4 c);
    void drawAll();
    void calcLights();
    void freeLights();
    
    void goProjection();
    void goOrtho();
    void enableDepth();
    void disableDepth();

    glm::mat4 getProjection();
    glm::mat4 getView();
    glm::vec3 getCameraPos();
    glm::vec2 worldToScreen(glm::vec3 pos);

    
    void loadChars(std::string const);

    void freeSrc();
    void freeMshs();
    void freeTexts();

    void toggleFullScreen();

    void extractFrustumPlanes();
    bool isAABBinFrustum(const glm::vec3& min, const glm::vec3& max) const;

    //TODO: debug
    static void GLAPIENTRY MessageCallback(GLenum source,
        GLenum type,
        GLuint id,
        GLenum severity,
        GLsizei length,
        const GLchar* message,
        const void* userParam);
        // void printMat4(glm::mat4& const) const;
};