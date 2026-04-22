#ifndef CAMERA_H
#define CAMERA_H

#include "../../../lib/glad/include/glad/glad.h"
//#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct GLCamera
{
private:
    glm::vec3 position;
    glm::vec3 target;
    glm::vec3 up;

public:

    GLCamera(){
        position =  {0.f, 0.f, 3.f};
        target =    {0.f, 0.f, 0.f};
        up =        {0.f, 1.f, 0.f};

    }

    void setPos(glm::vec3 nPos){
        position = nPos;
    }

    void setTarget(glm::vec3 nTarget){
        target = nTarget;
    }

    void setUp(glm::vec3 nUp){
        up = nUp;
    }

    glm::mat4 getViewMatrix()
    {
        return glm::lookAt(position, target, up);
    }

    glm::vec3 getPos()
    {
        return position;
    }

};

#endif