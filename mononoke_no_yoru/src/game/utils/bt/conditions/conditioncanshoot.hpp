#pragma once
#include <game/utils/bt/node.hpp>

struct BTConditionCanShoot : BTNode {

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        bool canShoot = ectx.cdown[CooldownType::Shoot].isReady();
       return  canShoot  ? BTNodeStatus::success : BTNodeStatus::fail;
    }


};
