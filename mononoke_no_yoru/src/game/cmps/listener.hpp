#pragma once
#include <string>
#include <iostream>
#include "../utils/vec3d.hpp"

struct CListener {

    struct ListenerAttributes {

        vec3D<float> position{0,0,0};
        vec3D<float> velocity{0,0,0};
        vec3D<float> forward{0,0,0};
        vec3D<float> up{0,1,0};

    };

    ListenerAttributes attributes;
    int scene;

    void updateAttributes(vec3D<float> p, vec3D<float> v, vec3D<float> f){
         
        attributes.position = p;
        attributes.velocity = v;
        attributes.forward = f;

    }

};
