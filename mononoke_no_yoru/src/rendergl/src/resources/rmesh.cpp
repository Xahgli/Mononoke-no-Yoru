#include "rmesh.h"

#include "../../../game/utils/routeMan.hpp"
#include "../../../game/types.hpp"
#include <iostream>
#include <string>


ResourceMesh::ResourceMesh(std::string path)
{
    loadModel(path);
    setupMesh();
}

ResourceMesh::~ResourceMesh()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void ResourceMesh::run()
{
    if (shader) {
        shader->run();
    }

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(indices.size()), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

std::string ResourceMesh::getName() noexcept
{
    return this->name;
}

void ResourceMesh::setName(const std::string n)
{
    this->name = n;
}

void ResourceMesh::setShader(std::shared_ptr<ResourceShader> s)
{
    this->shader = s;
}

std::shared_ptr<ResourceShader> ResourceMesh::getShader()
{
    return this->shader;
}

int ResourceMesh::setTexture(std::shared_ptr<ResourceTexture> newTexture)
{
    if(!this->searchTextureByName(newTexture->getName())){
        this->textures.push_back(newTexture);
        return this->textures.size() - 1;
    }else{
        return this->searchTIDByName(newTexture->getName());
    }
}

std::shared_ptr<ResourceTexture> ResourceMesh::getTextureByName(std::string const &name)
{
    return this->searchTextureByName(name);
}

std::shared_ptr<ResourceTexture> ResourceMesh::getTextureByID(int const &i)
{
    return this->textures.at(i);
}

const std::vector<std::shared_ptr<ResourceTexture>> &ResourceMesh::getTextures()
{
    return this->textures;
}

void ResourceMesh::setMaterial(std::shared_ptr<ResourceMaterial> mtl)
{
    if(this->shininess != -1){
        mtl->setAmbient(this->ambient);
        mtl->setDiffuse(this->diffuse);
        mtl->setSpecular(this->specular);
        mtl->setShininess(this->shininess);
    
        this->material = mtl;
    }
}

std::shared_ptr<ResourceMaterial> ResourceMesh::getMaterial()
{
    return this->material;
}

void ResourceMesh::addChar(std::shared_ptr<ResourceChar> c)
{
    this->chars.push_back(c);
}

std::shared_ptr<ResourceChar> ResourceMesh::getChar(int const i) const
{
    return this->chars.at(i);
}

glm::vec3 ResourceMesh::getDimensions()
{
    return dimensions;
}

glm::vec3 ResourceMesh::getMinAABB()
{
    return min;
}

glm::vec3 ResourceMesh::getMaxAABB()
{
    return max;
}

std::shared_ptr<ResourceTexture> ResourceMesh::searchTextureByName(std::string const &n)
{
    for(auto i : this->textures){
        if(i->getName() == n){
            return i;
        }
    }

    return {};
}

int ResourceMesh::searchTIDByName(std::string const &n)
{
    for(int i = 0; i < this->textures.size(); i++){
        if(this->textures.at(i)->getName() == n)
            return i;
    }
    return -1;
}

void ResourceMesh::loadModel(std::string const &path)
{
    // read file via ASSIMP
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs | aiProcess_CalcTangentSpace);
    // check for errors
    if(!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) // if is Not Zero
    {
        std::cout << "ERROR::ASSIMP:: " << importer.GetErrorString() << std::endl;
        return;
    }

    // process ASSIMP's root node recursively
    processNode(scene->mRootNode, scene);
}

void ResourceMesh::processNode(aiNode *node, const aiScene *scene)
{
    for(unsigned int i = 0; i < node->mNumMeshes; i++)
        {
            // the node object only contains indices to index the actual objects in the scene. 
            // the scene contains all the data, node is just to keep stuff organized (like relations between nodes).
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            aiMaterial* mtl = scene->mMaterials[mesh->mMaterialIndex];
            processMesh(mesh);
            processMaterial(mtl);
        }
        // after we've processed all of the meshes (if any) we then recursively process each of the children nodes
        for(unsigned int i = 0; i < node->mNumChildren; i++)
        {
            processNode(node->mChildren[i], scene);
        }
}

void ResourceMesh::processMesh(aiMesh *mesh)
{
    for(unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        Vertex vertex;
        glm::vec3 vector; // we declare a placeholder vector since assimp uses its own vector class that doesn't directly convert to glm's vec3 class so we transfer the data to this placeholder glm::vec3 first.
        // positions
        vector.x = mesh->mVertices[i].x;
        vector.y = mesh->mVertices[i].y;
        vector.z = mesh->mVertices[i].z;
        vertex.Position = vector;

        min.x = std::min(min.x, vector.x);
        min.y = std::min(min.y, vector.y);
        min.z = std::min(min.z, vector.z);

        max.x = std::max(max.x, vector.x);
        max.y = std::max(max.y, vector.y);
        max.z = std::max(max.z, vector.z);

        // normals
        if (mesh->HasNormals())
        {
            vector.x = mesh->mNormals[i].x;
            vector.y = mesh->mNormals[i].y;
            vector.z = mesh->mNormals[i].z;
            vertex.Normal = vector;
        }
        // texture coordinates
        if(mesh->mTextureCoords[0]) // does the mesh contain texture coordinates?
        {
            glm::vec2 vec(0.f);
            // a vertex can contain up to 8 different texture coordinates. We thus make the assumption that we won't 
            // use models where a vertex can have multiple texture coordinates so we always take the first set (0).
            vec.x = mesh->mTextureCoords[0][i].x; 
            vec.y = mesh->mTextureCoords[0][i].y;
            vertex.TexCoords = vec;
        }
        else
            vertex.TexCoords = glm::vec2(-1.0f, -1.0f);

        vertices.push_back(vertex);
    }

    dimensions = max - min; 

    // now wak through each of the mesh's faces (a face is a mesh its triangle) and retrieve the corresponding vertex indices.
    for(unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        aiFace face = mesh->mFaces[i];
        // retrieve all indices of the face and store them in the indices vector
        for(unsigned int j = 0; j < face.mNumIndices; j++)
            indices.push_back(face.mIndices[j]);        
    }
    //DEBUG_LOG("Las dimensiones son: " << dimensions.x << ", " << dimensions.y << ", " << dimensions.z);
}

void ResourceMesh::setupMesh()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
  
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);  

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), 
                 &indices[0], GL_STATIC_DRAW);

    // vertex positions
    glEnableVertexAttribArray(0);	
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    // vertex normals
    glEnableVertexAttribArray(1);	
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));
    // vertex texture coords
    glEnableVertexAttribArray(2);	
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));

    glBindVertexArray(0);
}

void ResourceMesh::processMaterial(aiMaterial *mtl)
{
    aiColor3D color(0.0f, 0.0f, 0.0f);
    
    //ambient
    if (AI_SUCCESS == mtl->Get(AI_MATKEY_COLOR_AMBIENT, color)) {
        this->ambient = {color.r, color.g, color.b};
    }

    // diffuse
    if (AI_SUCCESS == mtl->Get(AI_MATKEY_COLOR_DIFFUSE, color)) {
        this->diffuse = {color.r, color.g, color.b};
    }

    //specular
    if (AI_SUCCESS == mtl->Get(AI_MATKEY_COLOR_SPECULAR, color)) {
        this->specular = {color.r, color.g, color.b};
    }

    int sh{0};
    //shininess
    if (AI_SUCCESS == mtl->Get(AI_MATKEY_SHININESS, sh)) {
        this->shininess = sh;
    }
}
