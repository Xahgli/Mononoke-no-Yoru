#pragma once

#include "tentitie.h"

struct TLight : TEntity{
    ~TLight() override;
    void draw(glm::mat4& transform) override;

    void setPos(glm::vec3 const&);
    void setColor(glm::vec3 const);
    void setStrength(int const&);

    glm::vec3 getPos();
    glm::vec3 getColor();
    int getStrength();
    glm::vec3 getCoeff();

    private:
        glm::vec3 pos{0.f, 0.f, 0.f};
        glm::vec3 diffColor{1.f, 1.f, 1.f};
        int strength;
};