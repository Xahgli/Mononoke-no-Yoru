#pragma once

#include <iostream>
#include <fstream>
#include <tuple>
#include <vector>
#include <queue>
#include <cmath>
#include <unordered_map>
#include "../utils/point3d.hpp"


struct Edge {
    int a, b;

    Edge(int x, int y) {
        if (x < y) { a = x; b = y; }
        else       { a = y; b = x; }
    }

    bool operator==(const Edge& other) const {
        return a == other.a && b == other.b;
    }
};

// Hasher para Edge
struct EdgeHasher {
    std::size_t operator()(const Edge& e) const {
        return std::hash<int>()(e.a) ^ (std::hash<int>()(e.b) << 1);
    }
};

struct PointHasher {
    size_t operator()(const Point3D_t& p) const {
        size_t h1 = std::hash<float>{}(p.x);
        size_t h2 = std::hash<float>{}(p.y);
        size_t h3 = std::hash<float>{}(p.z);
        return h1 ^ (h2 << 1) ^ (h3 << 2);
    }
};

inline bool operator==(const Point3D_t& a, const Point3D_t& b) {
    constexpr float epsilon = 1e-5f;
    return std::fabs(a.x - b.x) < epsilon &&
           std::fabs(a.y - b.y) < epsilon &&
           std::fabs(a.z - b.z) < epsilon;
}


struct Polygon {
    int vertices[3];
    int neighbors[3] = {-1, -1, -1}; // Índices, no punteros
    Point3D_t center;
    float level = 0.0f;
    float room  = 0.0f;
};

struct CNavMesh {
    std::vector<Point3D_t> vertices;
    std::vector<Polygon> polygons;

    public:

    Polygon* findContainingPolygon(const Point3D_t& pos) {
        // Proyección del punto jugador al plano XZ
        float px = pos.x;
        float pz = pos.z;

        for (auto &polygon : polygons) {
            const Point3D_t &a3 = vertices[polygon.vertices[0]];
            const Point3D_t &b3 = vertices[polygon.vertices[1]];
            const Point3D_t &c3 = vertices[polygon.vertices[2]];

            // Proyectamos los vértices al plano XZ
            float ax = a3.x, az = a3.z;
            float bx = b3.x, bz = b3.z;
            float cx = c3.x, cz = c3.z;

            if (pointInTriangle2D(px, pz, ax, az, bx, bz, cx, cz)) {
                return &polygon;
            }
        }
        return nullptr;
    }

    bool pointInTriangle2D(
        float px, float pz,
        float ax, float az,
        float bx, float bz,
        float cx, float cz)
    {
        // Verificar y corregir orientación
        float cross2D = (bx - ax)*(cz - az) - (bz - az)*(cx - ax);
        if (cross2D < 0.0f) {
            std::swap(bx, cx);
            std::swap(bz, cz);
        }

        // Vectores para baricéntricas
        float v0x = cx - ax, v0z = cz - az;
        float v1x = bx - ax, v1z = bz - az;
        float v2x = px - ax, v2z = pz - az;

        float d00 = v0x*v0x + v0z*v0z;
        float d01 = v0x*v1x + v0z*v1z;
        float d11 = v1x*v1x + v1z*v1z;
        float d20 = v2x*v0x + v2z*v0z;
        float d21 = v2x*v1x + v2z*v1z;

        float denom = d00 * d11 - d01 * d01;
        if (std::abs(denom) < 1e-6f) {
            // triángulo degenerado
            return false;
        }
        float invDenom = 1.0f / denom;
        float v = ( d11 * d20 - d01 * d21) * invDenom;
        float w = (-d01 * d20 + d00 * d21) * invDenom;
        float u = 1.0f - v - w;

        const float EPS = 1e-3f;
        return (u >= -EPS) && (v >= -EPS) && (w >= -EPS);
    }

};