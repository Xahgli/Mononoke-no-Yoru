#include "rtexture.h"

#include "../../../game/utils/routeMan.hpp"
#include "../../../game/types.hpp"

ResourceTexture::ResourceTexture(std::string path)
{
    this->loadTexture(path); 
}

void ResourceTexture::run()
{
}

std::string ResourceTexture::getName() noexcept
{
    return this->name;
}

void ResourceTexture::setName(const std::string n)
{
    this->name = n;
}

unsigned int ResourceTexture::getID()
{
    return _ID;
}

std::pair<int, int> ResourceTexture::getSize()
{
    return std::pair<int, int>(this->width, this->height);
}

void ResourceTexture::loadTexture(std::string const& path)
{
    glGenTextures(1, &_ID);
    glBindTexture(GL_TEXTURE_2D, _ID);
    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // load and generate the texture
    unsigned char *data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
    if (data)
    {
        if (nrChannels == 3) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        } else if (nrChannels == 4) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        } else {
            std::cout << "Error: Formato de imagen desconocido con " << nrChannels << " canales" << std::endl;
        }
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        this->_ID = -1;
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);
}
