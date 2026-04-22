#pragma once
#include <game/utils/bt/node.hpp>

struct BTConditionSeePlayer : BTNode {

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        bool see_player = ectx.vis.seen;

        if ( see_player ) {
            return BTNodeStatus::success;
        }
       return BTNodeStatus::fail;
    }
};
