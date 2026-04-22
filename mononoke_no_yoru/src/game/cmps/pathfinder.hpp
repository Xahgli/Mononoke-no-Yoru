#pragma once

#include "navmesh.hpp"
#include <vector>


struct CPathfinder {
    Polygon* currentPosition = nullptr;
    Polygon* target = nullptr;
    std::vector<Point3D_t> path{};
    size_t currentPathIndex = 0;
    bool achieved = false;
    float level = 0;
    int lastPatrolIndex = -1;
};

