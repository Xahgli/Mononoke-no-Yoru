#pragma once
#include <game/utils/bt/node.hpp>
#include <game/utils/_aux/phy.hpp>

struct BTConditionInSafeZone : BTNode {

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        float distance = ectx.ai.tdistance;
        bool condition =  (distance >= ectx.ai.min_distance && distance <= ectx.ai.max_distance );
        return condition ? BTNodeStatus::success : BTNodeStatus::fail;
    }


};
