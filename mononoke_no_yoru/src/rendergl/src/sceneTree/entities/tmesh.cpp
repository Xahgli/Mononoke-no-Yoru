#include "tmesh.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>
#include "../../../../game/types.hpp"

TMesh::~TMesh()
{}

void TMesh::draw(glm::mat4 &transform)
{ 
    this->mesh->getShader()->run();
    if(is3d){
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS); 
    }else{
        glDisable(GL_DEPTH_TEST);
    }

    this->mesh->getShader()->setMat4("model", transform);
    this->mesh->getShader()->setVec4("color", this->color);

    if(this->idToDraw != -1){
        if(this->isChar){
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, this->mesh->getChar(this->idToDraw)->getTextID());
            this->mesh->getShader()->setBool("useTexture", true);
            this->mesh->getShader()->setBool("isFontTexture", true);
    
            this->mesh->getShader()->setInt("ourTexture", 0);
        }else{
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, this->mesh->getTextureByID(this->idToDraw)->getID());
            this->mesh->getShader()->setBool("useTexture", true);
            this->mesh->getShader()->setBool("isFontTexture", false);
    
            this->mesh->getShader()->setInt("ourTexture", 0);
        }
    }else{
        glBindTexture(GL_TEXTURE_2D, 0);
        this->mesh->getShader()->setBool("useTexture", false);
    }

    if(this->isLight){
        this->mesh->getShader()->setBool("isLightSource", true);
    }else{
        this->mesh->getShader()->setBool("isLightSource", false);
    }
   
    if(!this->isLight && this->mesh->getMaterial()){
        this->mesh->getShader()->setVec3("material.ambient", this->mesh->getMaterial()->getAmbient());
        this->mesh->getShader()->setVec3("material.diffuse", this->mesh->getMaterial()->getDiffuse());
        this->mesh->getShader()->setVec3("material.specular", this->mesh->getMaterial()->getSpecular());
        this->mesh->getShader()->setFloat("material.shininess", this->mesh->getMaterial()->getShininess());
    }

    this->mesh->run();
}

void TMesh::setMesh(std::shared_ptr<ResourceMesh> m)
{
    this->mesh = m;
}

void TMesh::setColor(glm::vec4 c)
{
    this->color = c;
}

void TMesh::set3d(bool is3d)
{
    this->is3d = is3d;
}

void TMesh::setIdDraw(int const id)
{
    this->idToDraw = id;
}

void TMesh::setChar(bool isc)
{
    this->isChar = isc;
}

void TMesh::setisLight(bool isl)
{
    this->isLight = true;
}
