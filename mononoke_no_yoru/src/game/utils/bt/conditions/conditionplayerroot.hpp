#pragma once
#include <game/utils/bt/node.hpp>
#include <game/utils/_aux/phy.hpp>

struct BTConditionIsPlayerRoot : BTNode {

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        auto const& player = ectx.LM.getEntityByTag<TPlayer>();
        auto const& state = ectx.LM.getComponent<CState>(player).currentState;
        bool condition =  (state == State_t::Root);
        return condition ? BTNodeStatus::success : BTNodeStatus::running;
    }


};
