#pragma once

#include "resource.h"

#include <ft2build.h>
#include FT_FREETYPE_H 

#include <iostream>
#include <glm/glm.hpp>

struct ResourceChar : Resource{
    ResourceChar(std::string);

    void run() override;
    std::string getName() noexcept override;
    void setName(const std::string) override;

    void loadChar(char const);

    glm::ivec2 getSize() const;
    glm::ivec2 getBearing() const;
    unsigned int getAdvance() const;
    unsigned int getTextID() const;

    private:
    std::string name{};

    unsigned int textureID;  // ID handle of the glyph texture
    glm::ivec2   size;       // Size of glyph
    glm::ivec2   bearing;    // Offset from baseline to left/top of glyph
    unsigned int advance;    // Offset to advance to next glyph
};