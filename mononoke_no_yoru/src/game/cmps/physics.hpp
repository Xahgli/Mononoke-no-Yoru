#pragma once
#include <math.h>
#include "../utils/vec3d.hpp"

struct CPhysics {
    vec3D<float> position{0.f,0.f,0.f};
    vec3D<float> prevpos{0.f,0.f,0.f};
    vec3D<float> velocitys{0.f,0.f,0.f};
    bool isJumping{false};
    bool isGrounded{true};

    float gravity{0.f};
    float jump{0.f};

    float orientation   { 0.0f }; // radianes


    float v_linear      { 0.0f }; // pixel * fotograma
    float v_angular     { 0.0f }; // radianes * fotograma

    float a_linear      { 0.0f };
    float a_angular     { 0.0f };
    float KMaxVLin      { 30.f }; // Velocidad maxima
    float slowPer       {  1.f }; // Porcentaje de slow

    float restitution   { 0.0f }; // nivel de rebot 1.0f rebote perfector, 0.0f sin rebote

    float kMaxAlin { KMaxVLin/0.5f}; // Acceleracion lineal maxima
    float KMaxVAng { 3*std::numbers::pi }; // Velocidad angular maxima, si una vuelta es 2PI, giramos maximo 1 vuelta y media.
    float kMaxAAng { KMaxVAng/2.f}; // Acceleracion angular maxima

    float kEpsilon { 0.1f }; // Como usamos float esto nos ayuda a saber cuadno un valor es muy cercano a 0.
    float kDrag    { 0.9f }; // Rozamiento

    float mass { 1.f }; // Masa del objeto

    bool rooted { false }; // Si el objeto esta enraizado
};