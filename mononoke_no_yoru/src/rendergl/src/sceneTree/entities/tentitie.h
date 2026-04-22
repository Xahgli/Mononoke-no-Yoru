#pragma once

#include <glm/glm.hpp>

struct TEntity{
    virtual ~TEntity();
    virtual void draw(glm::mat4&) = 0;
};
