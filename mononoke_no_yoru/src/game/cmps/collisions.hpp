#pragma once
#include "../utils/vec3d.hpp"
#include <array>

struct CCollider {

    struct OBB {
        float Yrotation;
        vec3D<float> dimensions;                  // Dimensiones (ancho, alto, profundidad)
        std::array<vec3D<float>, 3> axes;         // Ejes locales: X, Y, Z
        std::array<vec3D<float>, 8> vertices;     // 8 vértices del OBB
        struct Plane {
            vec3D<float> normal;                  // Normal del plano
            float d;                              // Distancia al origen
        };
        std::array<Plane, 6> planes;              // Planos que definen las caras
        std::array<float, 3> maxProj;             // Máximas proyecciones en ejes locales
        std::array<float, 3> minProj;             // Mínimas proyecciones en ejes locales
    };

    // Tipos de Colisionadoes
    enum class Type {
            SPHERE  // Esfera 
        ,   AABB    // Cubo
        ,   CAPSULE // Capsula
        ,   OBB    // Cubo no alineado
    };

    Type type;                          // Tipo de colisionador
    OBB  obb{};                         // Datos del obb, si procede
    vec3D<float> worldPosition{};       //Poscion del collider en el mundo
    float       orientation {0};        // Orientacion del collider
    vec3D<float> size{};                // Dimensiones para AABB (X, Y, Z)
    float radius {0};                   // Para colisiones esféricas y cápsulas
    float height {0};                   // Para cápsulas
    vec3D<float> offset {};             // Offset desde el centro de la entidad
    bool isTrigger { false };           // Si es un "gatillo" (no bloquea, solo detecta)
    bool debbug { false };              // bool para debugear el collider
    vec3D<int> bug_color{0, 255, 0};    // Color del debug
    int alpha { 80 };                   // Transparencia

};