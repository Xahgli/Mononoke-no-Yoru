#pragma once

#include "resource.h"
#include <string>

#include "../../../lib/glad/include/glad/glad.h"
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

struct ResourceShader : Resource{
    ResourceShader(std::string);

    void run();
    std::string getName() noexcept;
    void setName(std::string);

    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;
    void setMat4(const std::string &name, const glm::mat4 &mat) const;
    void setVec4(const std::string &name, const glm::vec4 &vec) const;
    void setVec3(const std::string &name, const glm::vec3 &vec) const;

    bool isLight() const;

    private:
        unsigned int _ID{};
        std::string name{};

        void createShader(const char *, const char *);
        void checkCompileErrors(unsigned int shader, std::string type);
};