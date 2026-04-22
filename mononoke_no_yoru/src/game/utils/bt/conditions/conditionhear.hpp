#pragma once
#include <game/utils/bt/node.hpp>

struct BTConditionHearSomething : BTNode {

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        bool see_player = ectx.vis.seen;
        bool hear_player = ectx.vis.hearing;


        if ( !see_player && hear_player ) {
            return BTNodeStatus::success;
        }
       return BTNodeStatus::fail;
    }
};
