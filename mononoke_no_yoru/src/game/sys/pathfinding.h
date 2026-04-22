#pragma once

#include "../types.hpp"
#include <vector>

struct PathfindingSystem {
    using SCMPs = MP::TypeList<CPathfinder, CPhysics, AIComponent>;
    using STAGs = MP::TypeList<>;

    struct Node {
        Polygon* polygon;
        float gCost;
        float hCost;
        float fCost;
        Node* parent;
    };

    struct NodeComparator {
        bool operator()(const Node* a, const Node* b) const {
            return a->fCost > b->fCost;
        }
    };

    float distanceBetweenPolygons(const Polygon*, const Polygon*);
    std::vector<Point3D_t> aStarPathfinding(Polygon*, Polygon*, CNavMesh&);
    void update(LevelManager&);
};