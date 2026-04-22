#include "rchar.h"

#include "../../../game/types.hpp"

ResourceChar::ResourceChar(std::string path){

    loadChar(path[0]);
}

void ResourceChar::run(){

};

std::string ResourceChar::getName() noexcept{
    return this->name;
};

void ResourceChar::setName(const std::string s){
    this->name = s;
}

void ResourceChar::loadChar(char const ch) {

    FT_Library ft;
    if (FT_Init_FreeType(&ft))
    {
        std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
        return;
    }

    FT_Face face;
    if (FT_New_Face(ft, "./assets/fonts/ReggaeOne-Regular.ttf", 0, &face))
    {
        std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;  
        return;
    }

    FT_Set_Pixel_Sizes(face, 0, 48); 

    if (FT_Load_Char(face, ch, FT_LOAD_RENDER))
    {
        std::cout << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;  
        return;
    }

    // generate texture
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RED,
        face->glyph->bitmap.width,
        face->glyph->bitmap.rows,
        0,
        GL_RED,
        GL_UNSIGNED_BYTE,
        face->glyph->bitmap.buffer
    );

    // save the info
    this->textureID = texture;
    this->size = glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows);
    this->bearing = glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top);
    this->advance = face->glyph->advance.x;

    FT_Done_Face(face);
    FT_Done_FreeType(ft);
}
glm::ivec2 ResourceChar::getSize() const
{
    return this->size;
}
glm::ivec2 ResourceChar::getBearing() const
{
    return this->bearing;
}
unsigned int ResourceChar::getAdvance() const
{
    return this->advance;
}
unsigned int ResourceChar::getTextID() const
{
    return this->textureID;
};
