#pragma once
#include "raylib.h"
#include "renderer.hpp"
#include <raymath.h>
#include <unordered_map> // Para std::unordered_map
#include <string>        // Para std::string
#include <vector>




class RaylibFacade : public Renderer { 

private:
    Camera3D cam{};
    std::unordered_map<std::string, Model> models_{};
    std::unordered_map<std::string, Texture2D> textures_{};

    void load_texture(Model*, std::string const&);
    Model* load_model(std::string const&);
    bool hasTexture(Model const&) const;
    Texture2D* getTexture(std::string const&);
    
public:

    RaylibFacade();
    ~RaylibFacade();
    RaylibFacade(const RaylibFacade&) = delete;
    RaylibFacade& operator=(const RaylibFacade&) = delete;

    void initGame(int w, int h, const char* t) override;
    void closeGame() override;
    bool gameShouldClose() override;
    void initFrame() override;
    void endFrame() override;
    void go3D() override;
    void go2D() override;
    float getFrameTime() override;
    void setTargetFPS(int fps) override;
    int getFPS() override;
    int getScreenWidth() override;
    int getScreenHeight() override;

    void pollEvents() override;
    bool isKeyPressed(int key) override;
    bool isKeyReleased(int key) override;
    bool isMButtonPressed(int button) override;
    bool isMButtonReleased(int button) override;
    int getMouseX() override;
    int getMouseY() override;

    void initCamera(vec3D<float> pos, vec3D<float> target, vec3D<float> up) override;
    void updateCamera(vec3D<float> pos, vec3D<float> target, vec3D<float> up) override;

    ModelInfo getModel(std::string const&, std::string const&) override;
    void drawObject(RenderObjectType type, ModelInfo& mod, vec3D<float> pos, vec3D<float> dim, vec3D<float> rot, bool onlyLines, int r, int g, int b, int a) override;
    void drawText(const char* text, int x, int y, int fontSize, int r, int g, int b, int a) override;
    void drawText(const char* text, vec3D<float> pos, int fontSize, int r, int g, int b, int a) override;

    void drawLight(RenderObjectType type, ModelInfo& mod, vec3D<float> pos, vec3D<float> dim, vec3D<float> rot, float r, float g, float b, int a);
    void drawAll() override;

    void initShaders() override;

    TextureInfo loadTexture(const char* file) override;
    void loadTextures(ModelInfo&, std::vector<std::string> const&) override;

    
    void freeTextures() override;
    void freeModels() override;
    void freeResources() override;


    void drawTexture(TextureInfo& texture, int x, int y, int r, int g, int b, int a) override;
   // void unloadTexture(TextureInfo texture) override;

    // std::unique_ptr<Image, ImageDeleter> loadImageAnim(const char* file, int*) override;
    // std::unique_ptr<Texture2D, Texture2DDeleter> loadTextureFromImage(Image* img) override;
    // void unloadImage(Image* img) override;
    // void updateTexture(Texture2D* texture, Image* img, int currentFrame) override;

    std::pair<int,int> getScreenSizes() override;
    void ToggleFullScreen() override;
    vec3D<float> GetWorldToScreen(vec3D<float> pos) override;
    float GetMouseCastRay(vec3D<float>) override;
};