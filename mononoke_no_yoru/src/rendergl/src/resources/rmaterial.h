#pragma once

#include "resource.h"

#include <glm/glm.hpp>

struct ResourceMaterial : Resource{
    ResourceMaterial(std::string);

    void run() override;
    std::string getName() noexcept override;
    void setName(const std::string) override;

    void setAmbient(glm::vec3);
    void setDiffuse(glm::vec3);
    void setSpecular(glm::vec3);
    void setShininess(int);

    glm::vec3 getAmbient();
    glm::vec3 getDiffuse();
    glm::vec3 getSpecular();
    int getShininess();
    
    private:
    std::string name{};

    glm::vec3 ambient   {glm::vec3(1.0f)};
    glm::vec3 diffuse   {glm::vec3(1.0f)};
    glm::vec3 specular  {glm::vec3(1.0f)};
    float shininess     {32.0f};
};