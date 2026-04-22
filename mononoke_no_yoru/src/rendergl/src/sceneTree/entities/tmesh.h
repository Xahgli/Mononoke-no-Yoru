#pragma once

#include <memory>

#include "tentitie.h"
#include "../../resources/rmesh.h"
#include "../../resources/rtexture.h"
#include "../../resources/resourceman.hpp"
#include "../../../../engine/render/rendertypes.h"

struct TMesh : TEntity{
    ~TMesh();

    void draw(glm::mat4& transform) override;
    void setMesh(std::shared_ptr<ResourceMesh>);

    void setColor(glm::vec4);

    void set3d(bool is3d);
    void setIdDraw(int const id);
    void setChar(bool isc);
    void setisLight(bool isl);

    private:
        std::shared_ptr<ResourceMesh> mesh;

        glm::vec4 color{};
        bool is3d{false};
        bool isChar{false};
        bool isLight{false};
        int idToDraw{-1};
};