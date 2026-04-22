#pragma once
#include <cstdint>
#include "../../types.hpp"

struct EntityContext_t {
    // Reference to EntityManager
    LevelManager&   LM;
    Entity&         entity;
    AIComponent&    ai;
    CPhysics&       phy;
    const float     dt;
    CPerception&    vis;
    CCooldown&      cdown;
};


enum class BTNodeStatus : uint8_t {
        success
    ,   fail
    ,   running
};

struct BTNode {
    struct Deleter{ void operator()(BTNode* n) { n->~BTNode(); } };
    BTNode()          = default;
    virtual ~BTNode() = default;
    
    BTNode(const BTNode&)            = delete;
    BTNode(BTNode&&)                 = delete;
    BTNode& operator=(const BTNode&) = delete;
    BTNode& operator=(BTNode&&)      = delete;

    virtual BTNodeStatus run(EntityContext_t& ectx) noexcept = 0;

};