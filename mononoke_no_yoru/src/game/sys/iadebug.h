#pragma once
#include <engine/render/facadeMan.hpp>
#include <game/types.hpp>

// Forward declarations
struct ImFont;

struct IADebugSystem {

    using SCMPS = MP::TypeList<AIComponent, CCollider>;
    using STAGS = MP::TypeList<TEnemy>;



    IADebugSystem () = default;
    void update(LevelManager&,FacadeMan&) noexcept;
    void updateIAParamsDebug(LevelManager&) noexcept;
    Entity& getSelEntity(LevelManager& LM) ;
    void getNextID(LevelManager& LM) noexcept;
    void getPrevID(LevelManager& LM) noexcept;
    bool isValidEntity(Entity& e) const noexcept;
    std::optional<std::reference_wrapper<Entity>> findNextValid(LevelManager& LM, int start, int end, int step) noexcept;

private:
    std::size_t  m_selEntity{2};
    bool focus_ia{false};

};
