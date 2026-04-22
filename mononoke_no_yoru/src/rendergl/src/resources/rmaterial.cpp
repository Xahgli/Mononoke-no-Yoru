#include "rmaterial.h"

#include "../../../game/types.hpp"

ResourceMaterial::ResourceMaterial(std::string name)
{
}

void ResourceMaterial::run()
{
}

std::string ResourceMaterial::getName() noexcept
{
    return name;
}

void ResourceMaterial::setName(const std::string n)
{
    this->name = n;
}

void ResourceMaterial::setAmbient(glm::vec3 na)
{
    this->ambient = na;
}

void ResourceMaterial::setDiffuse(glm::vec3 nd)
{
    this->diffuse = nd;
}

void ResourceMaterial::setSpecular(glm::vec3 ns)
{
    this->specular = ns;
}

void ResourceMaterial::setShininess(int nsh)
{
    this->shininess = nsh;
}

glm::vec3 ResourceMaterial::getAmbient()
{
    return this->ambient;
}

glm::vec3 ResourceMaterial::getDiffuse()
{
    return this->diffuse;
}

glm::vec3 ResourceMaterial::getSpecular()
{
    return this->specular;
}

int ResourceMaterial::getShininess()
{
    return this->shininess;
}
