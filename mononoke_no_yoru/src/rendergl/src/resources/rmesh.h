#pragma once

#include <glm/glm.hpp>
#include <vector>
#include <memory>
#include <limits>

#include "../../../lib/glad/include/glad/glad.h"
#include <GLFW/glfw3.h>

#include "resource.h"
#include "rshader.h"
#include "rtexture.h"
#include "rmaterial.h"
#include "rchar.h"
#include "../../../engine/render/rendertypes.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

struct Vertex{
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;

};

struct ResourceMesh : Resource{
    std::vector<Vertex>      vertices;
    std::vector<unsigned int> indices;

    ResourceMesh(std::string);
    ~ResourceMesh();
    void run() override;

    std::string getName() noexcept override;
    void setName(const std::string) override; 
    
    void setShader(std::shared_ptr<ResourceShader>);
    std::shared_ptr<ResourceShader> getShader();

    int setTexture(std::shared_ptr<ResourceTexture>);
    std::shared_ptr<ResourceTexture> getTextureByName(std::string const &);
    std::shared_ptr<ResourceTexture> getTextureByID(int const &);
    const std::vector<std::shared_ptr<ResourceTexture>>& getTextures();

    void setMaterial(std::shared_ptr<ResourceMaterial>);
    std::shared_ptr<ResourceMaterial> getMaterial();

    void addChar(std::shared_ptr<ResourceChar>);
    std::shared_ptr<ResourceChar> getChar(int const) const;
    
    glm::vec3 getDimensions();
    glm::vec3 getMinAABB();
    glm::vec3 getMaxAABB();

    private:
        unsigned int VAO{}, VBO{}, EBO{};
        std::string name{};

        std::shared_ptr<ResourceShader> shader;
        std::vector<std::shared_ptr<ResourceTexture>> textures;
        std::shared_ptr<ResourceMaterial> material;
        //only for rectangle
        std::vector<std::shared_ptr<ResourceChar>> chars;

        glm::vec3 ambient   {glm::vec3(1.0f)};
        glm::vec3 diffuse   {glm::vec3(1.0f)};
        glm::vec3 specular  {glm::vec3(1.0f)};
        float shininess     {-1.0f};

        glm::vec3 min{std::numeric_limits<float>::max()};
        glm::vec3 max{std::numeric_limits<float>::min()};
        glm::vec3 dimensions{0.f};

        std::shared_ptr<ResourceTexture> searchTextureByName(std::string const&);
        int searchTIDByName(std::string const&);

        void loadModel(std::string const&);
        void processNode(aiNode*, const aiScene*);
        void processMesh(aiMesh*);

        void setupMesh();

        void processMaterial(aiMaterial*);
};