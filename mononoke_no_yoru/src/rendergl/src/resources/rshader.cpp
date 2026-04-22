#include "rshader.h"

#include <fstream>
#include <sstream>
#include <iostream>

#include "../../../game/types.hpp"

ResourceShader::ResourceShader(std::string path)
{
    if(path == "shader2d"){
        createShader("./assets/objects/shaders/vertex2d.shader", "./assets/objects/shaders/fragment2d.shader");
    }else if(path == "shader3d"){
        createShader("./assets/objects/shaders/vertex.shader", "./assets/objects/shaders/fragment.shader");
    }else if(path == "shaderlight"){
        createShader("./assets/objects/shaders/vertex.shader", "./assets/objects/shaders/fragmentlight.shader");
    }
}

void ResourceShader::run()
{
    glUseProgram(_ID); 
}

std::string ResourceShader::getName() noexcept
{
    return this->name;
}

void ResourceShader::setName(std::string n)
{
    this->name = n;
}

void ResourceShader::setBool(const std::string &name, bool value) const
{
    glUniform1i(glGetUniformLocation(_ID, name.c_str()), (int)value); 
}

void ResourceShader::setInt(const std::string &name, int value) const
{
    glUniform1i(glGetUniformLocation(_ID, name.c_str()), value); 
}

void ResourceShader::setFloat(const std::string &name, float value) const
{
    glUniform1f(glGetUniformLocation(_ID, name.c_str()), value); 
}

void ResourceShader::setMat4(const std::string &name, const glm::mat4 &mat) const
{
    GLint location = glGetUniformLocation(_ID, name.c_str());
    if (location == -1) {
        std::cerr << "Error en el shader: " << _ID << ": Uniform " << name << " no encontrado en el shader!" << std::endl;
    } else {
        glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(mat));
    }
}

void ResourceShader::setVec4(const std::string &name, const glm::vec4 &vec) const
{
    glUniform4fv(glGetUniformLocation(_ID, name.c_str()), 1, glm::value_ptr(vec));
}

void ResourceShader::setVec3(const std::string &name, const glm::vec3 &vec) const
{
    glUseProgram(_ID);
    glUniform3fv(glGetUniformLocation(_ID, name.c_str()), 1, glm::value_ptr(vec));
}

bool ResourceShader::isLight() const
{
    return this->name == "shaderlight";
}

void ResourceShader::createShader(const char* vertexPath, const char* fragmentPath)
{
    // leemos los shaders desde un archivo
    std::string vertexCode;
    std::string fragmentCode;
    std::ifstream vShaderFile;
    std::ifstream fShaderFile;
    // nos aseguramos de que se ejecuten las excepciones en caso de que sea necesario
    vShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
    try 
    {
        // abrimos los archivos
        vShaderFile.open(vertexPath);
        fShaderFile.open(fragmentPath);
        std::stringstream vShaderStream, fShaderStream;
        // leemos los buffers y los ahcemos streams
        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();
        // cerramos archivos
        vShaderFile.close();
        fShaderFile.close();
        // convertimos streams a strings
        vertexCode   = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    }
    catch (std::ifstream::failure& e)
    {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what() << std::endl;
    }
    const char* vShaderCode = vertexCode.c_str();
    const char * fShaderCode = fragmentCode.c_str();
    // compilamos los shaders
    unsigned int vertex, fragment;
    // vertex shader
    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vShaderCode, NULL);
    glCompileShader(vertex);
    checkCompileErrors(vertex, "VERTEX");
    // fragment Shader
    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fShaderCode, NULL);
    glCompileShader(fragment);
    checkCompileErrors(fragment, "FRAGMENT");
    // shader Program
    _ID = glCreateProgram();
    glAttachShader(_ID, vertex);
    glAttachShader(_ID, fragment);
    glLinkProgram(_ID);
    checkCompileErrors(_ID, "PROGRAM");
    // eliminamos los shaders
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    glUseProgram(_ID);
}

void ResourceShader::checkCompileErrors(unsigned int shader, std::string type)
{
    // funcion para chekear que el shader se ha compilado/linkeado correctamente
    // ------------------------------------------------------------------------
    int success;
    char infoLog[1024];
    if (type != "PROGRAM")
    {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    }
    else
    {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success)
        {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    }
}
