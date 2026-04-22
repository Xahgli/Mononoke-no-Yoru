#pragma once

struct Point3D_t {
    float x { 0.f }, y {0.f}, z { 0.f};
};

struct WanderState {
        float targetOrientation {0};
        float timeUntilChange {0};
};