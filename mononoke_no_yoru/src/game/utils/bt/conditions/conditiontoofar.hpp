#pragma once
#include <game/utils/bt/node.hpp>
#include <game/utils/_aux/phy.hpp>

struct BTConditionTooFar : BTNode {

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        float distance = ectx.ai.tdistance;
        bool condition =  distance > ectx.ai.max_distance;
        return condition ? BTNodeStatus::success : BTNodeStatus::fail;
    }


};
