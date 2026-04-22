#pragma once
#include <memory>
#include <vector>
#include "../../game/utils/vec3d.hpp"
#include "rendertypes.h"
#include "raylib.h"
#include "../../rendergl/src/resources/rmesh.h"

// struct Texture;
// typedef Texture Texture2D;
// struct Image;
// struct Texture2DDeleter;
// struct ImageDeleter;
// struct Texture2DDeleter {
//     void operator()(Texture2D* tex) const {
//         if (tex) UnloadTexture(*tex);
//     }
// };

// struct ImageDeleter {
//     void operator()(Image* img) const {
//         if (img) UnloadImage(*img);
//     }
// };

struct ModelInfo {
    Model* raylibModel{nullptr};
    std::shared_ptr<ResourceMesh> openglModel{};
    int tID{-1};
};

struct TextureInfo{
    Texture2D* raylibTexture{nullptr};
    std::shared_ptr<ResourceMesh> openglModel{};
    int tID{-1};
    unsigned int glID_{};
};

class Renderer{

public:
    virtual ~Renderer() = default;

    // JUEGO
    virtual void initGame(int w, int h, const char* t) = 0;
    virtual void closeGame() = 0;
    virtual bool gameShouldClose() = 0;
    virtual void initFrame() = 0;
    virtual void endFrame() = 0;
    virtual void go3D() = 0;
    virtual void go2D() = 0;
    virtual float getFrameTime() = 0;
    virtual void setTargetFPS(int fps) = 0;
    virtual int getFPS() = 0;
    virtual int getScreenWidth() = 0;
    virtual int getScreenHeight() = 0;

    // INPUT
    virtual void pollEvents() = 0;
    virtual bool isKeyPressed(int key) = 0;
    virtual bool isKeyReleased(int key) = 0;
    virtual bool isMButtonPressed(int button) = 0;
    virtual bool isMButtonReleased(int button) = 0;
    virtual int getMouseX() = 0;
    virtual int getMouseY() = 0;

    // CAMARA
    virtual void initCamera(vec3D<float> pos, vec3D<float> target, vec3D<float> up) = 0;
    virtual void updateCamera(vec3D<float> pos, vec3D<float> target, vec3D<float> up) = 0;

    // DIBUJADO
    virtual void drawObject(RenderObjectType type, ModelInfo& mod, vec3D<float> pos, vec3D<float> dim, vec3D<float> rot, bool onlyLines, int r, int g, int b, int a) = 0;
    virtual void drawText(const char* text, int x, int y, int fontSize, int r, int g, int b, int a) = 0;
    virtual void drawText(const char* text, vec3D<float> pos, int fontSize, int r, int g, int b, int a) = 0;
    virtual void drawLight(RenderObjectType type, ModelInfo& mod, vec3D<float> pos, vec3D<float> dim, vec3D<float> rot, float r, float g, float b, int a) = 0;
    virtual void drawAll() = 0;

    // RECURSOS
    virtual ModelInfo getModel(std::string const&, std::string const&) = 0;
    virtual TextureInfo loadTexture(const char*) = 0;
    virtual void loadTextures(ModelInfo&, std::vector<std::string> const&) = 0;
    virtual void drawTexture(TextureInfo& texture, int x, int y, int r, int g, int b, int a) = 0;
    virtual void freeResources() = 0;
    virtual void freeTextures() = 0;
    virtual void freeModels() = 0;
    virtual void initShaders() = 0;
    //virtual void unloadTexture(Texture2D* texture) = 0;

    // virtual std::unique_ptr<Image, ImageDeleter> loadImageAnim(const char* file, int* frames) = 0;
    // virtual std::unique_ptr<Texture2D, Texture2DDeleter> loadTextureFromImage(Image* img) = 0;
    // virtual void unloadImage(Image* img) = 0;
    // virtual void updateTexture(Texture2D* texture, Image* img, int currentFrame) = 0;

    // Screen
    virtual std::pair<int,int> getScreenSizes() = 0;
    virtual void ToggleFullScreen() = 0;
    virtual vec3D<float> GetWorldToScreen(vec3D<float>) = 0;
    virtual float GetMouseCastRay(vec3D<float>) = 0;


    enum class KeyboardKey : int {
        KEY_NULL = 0,
        KEY_SPACE = 32,
        KEY_A = 65,
        KEY_B = 66,
        KEY_D = 68,
        KEY_E = 69,
        KEY_F = 70,
        KEY_I = 73,
        KEY_K = 75,
        KEY_L = 76,
        KEY_P = 80,
        KEY_Q = 81,
        KEY_R = 82,
        KEY_S = 83,
        KEY_W = 87,
        KEY_Z = 90,
        KEY_ESCAPE = 256,
        KEY_ENTER = 257,
        KEY_CAPS_LOCK       = 280, 
        KEY_LEFT_SHIFT = 340,
        KEY_LEFT_CONTROL  = 341,
        KEY_LEFT_ALT      = 342,
        KEY_LEFT_SUPER    = 343,
        KEY_RIGHT_SHIFT   = 344,
        KEY_RIGHT_CONTROL = 345,
        KEY_RIGHT_ALT     = 346,
        KEY_RIGHT_SUPER   = 347
    };

    enum class MouseButton : int{
        MOUSE_BUTTON_LEFT = 0,
        MOUSE_BUTTON_RIGHT = 1
    };
};