#pragma once

#include "resource.h"
#include "../../../game/utils/stb_image.h"

#include "../../../lib/glad/include/glad/glad.h"
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>

struct ResourceTexture : Resource{
    ResourceTexture(std::string);

    void run() override;
    std::string getName() noexcept override;
    void setName(const std::string) override;

    unsigned int getID();
    std::pair<int, int> getSize();

    private:
        std::string name{};
        unsigned int _ID{};
        int width, height, nrChannels;

        void loadTexture(std::string const&);
};