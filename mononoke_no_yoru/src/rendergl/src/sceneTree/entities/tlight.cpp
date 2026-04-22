#include "tlight.h"

TLight::~TLight()
{
}

void TLight::draw(glm::mat4 &transform)
{
}

void TLight::setPos(glm::vec3 const &p)
{
    this->pos = p;
}

void TLight::setColor(glm::vec3 const c)
{
    this->diffColor = c;
}

void TLight::setStrength(int const &s)
{
    this->strength = s;
}

glm::vec3 TLight::getPos()
{
    return this->pos;
}

glm::vec3 TLight::getColor()
{
    return this->diffColor;
}

int TLight::getStrength()
{
    return this->strength;
}

glm::vec3 TLight::getCoeff()
{
    float linear{1.f}, quad{1.f};

    linear = 4.5f / strength;
    quad = 75.5f / (strength * strength);

    return glm::vec3(1.f, linear, quad);
}
