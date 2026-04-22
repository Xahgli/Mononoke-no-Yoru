#pragma once

#include "tentitie.h"

struct TCam : TEntity{
    ~TCam() override;
    void draw(glm::mat4& transform) override;
};