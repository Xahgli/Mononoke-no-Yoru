#pragma once
#include <game/utils/bt/node.hpp>

struct BTNodeAbort : BTNode {    

    BTNodeAbort(BTNode* c, BTNode* n) : condition{c}, son{n} {}


    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        auto c_state = (*condition).run(ectx);

        if (c_state == BTNodeStatus::success) return BTNodeStatus::fail;

        return (*son).run(ectx);
        
    }

private:
    BTNode* condition{};
    BTNode* son{};

};