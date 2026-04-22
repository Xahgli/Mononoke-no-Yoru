#include "mechanics.h"
#include "../utils/_aux/phy.hpp"
#include <game/utils/colisions/collisionmath.hpp>




void liberatePower(CMechanic& m, CState& state, CHealth& vida) {

    if (m.charged) {
        if (state.currentState != State_t::Root) state.duration = 0;
        vida.damageReduction = 1.f;
        m.currentAction = ACT_BIGSHOCK;
    }else {
        m.currentAction = ACT_SHOCK;
    }
    m.charged = false;
    m.isCharged = false;
    m.chargingTime = 0;
}

bool detectAABBAABB(const CCollider& c1, vec3D<float> const pos, vec3D<float> const size) {
    return (c1.worldPosition.x() - c1.size.x() / 2.f <= pos.x() + size.x() / 2.f &&
            c1.worldPosition.x() + c1.size.x() / 2.f >= pos.x() - size.x() / 2.f &&
            c1.worldPosition.y() - c1.size.y() / 2.f <= pos.y() + size.y() / 2.f &&
            c1.worldPosition.y() + c1.size.y() / 2.f >= pos.y() - size.y() / 2.f &&
            c1.worldPosition.z() - c1.size.z() / 2.f <= pos.z() + size.z() / 2.f &&
            c1.worldPosition.z() + c1.size.z() / 2.f >= pos.z() - size.z() / 2.f);
}


std::optional<vec3D<float>> isCheting(LevelManager& LM, CCollider& cc1, vec3D<float> dir) {
    std::optional<vec3D<float>> lastValidPos = std::nullopt;

    using MTAGs = MP::TypeList<TPassiveCollider>;
    using MCMPs = MP::TypeList<CCollider>;

    std::size_t attemps = 0;
    constexpr std::size_t maxAttemps = 15;
    bool abort = false;

    while (attemps < maxAttemps) {
        bool valid = true;
        LM.foreach<MCMPs,MTAGs>([&cc1,&lastValidPos,&valid,&abort](Entity const& e, CCollider const& cc2) {
            if (CollMath::detectCollision(cc1,cc2)) {
                if (e.hasTag<TDoor>() || e.hasTag<TWall>()) abort = true;
                
                valid = false;

                if(e.hasTag<TCamCollider>()) valid = true;
            }
        });
        if (abort) return lastValidPos;

        if (valid) lastValidPos = cc1.worldPosition - cc1.offset;
            
        cc1.worldPosition += (dir * 2); // Avanzar 2 bloques
        attemps++;
    }
        
    return lastValidPos;
    
}

vec3D<float>
MechanicsSystem::doDash(LevelManager& LM, CPhysics& p, CCollider& cc) const noexcept {
        // Calcular la direccioon del movimiento 
        vec3D<float> direccion {std::cos(p.orientation), 0, std::sin(p.orientation)};
        // Copiar el cc del jugador
        CCollider newCC = cc;
        // pequeña correccion en Y para evitar colision infinita con el suelo
        newCC.worldPosition.y() += 0.1f;
        auto lastValidPos = isCheting(LM,newCC,direccion);
        if(lastValidPos.has_value()){
            // Si el dash es valido, devolver la posicion
            return lastValidPos.value();
        }

        return p.position;
}

float
MechanicsSystem::calcPos(const CPhysics& p, const CRender& r, const int axis) const noexcept{
    if(axis == 0){
        return p.position.x() + (r.w/2.f) * std::cos(p.orientation) * 1.f;
    }else{
        return p.position.z() + (r.l/2.f) * std::sin(p.orientation) * 1.f;
    }
}

Point3D_t
MechanicsSystem::calcPos(const CPhysics& p,float dist) const noexcept{
        // Calcular la direccioon del movimiento 
        vec3D<float> direccion {std::cos(p.orientation), 0, std::sin(p.orientation)};
        // Calcular la nueva posicion 20 bloques adelante
        Point3D_t pos = p.position + ( direccion * dist);
        return pos;
}

float
MechanicsSystem::calcWidth(const CPhysics& p, const float& posZ) const noexcept{
    const float epsilon = 1e-5f;

    if(std::fabs(p.position.z() - posZ) < epsilon){
        return 3.f;
    }else{
        return 6.f;
    }
}

float
MechanicsSystem::calcHeigth(const CPhysics& p, const float& posX) const noexcept{
    const float epsilon = 1e-5f;

    if(std::fabs(p.position.x() - posX) < epsilon){
        return 3.f;
    }else{
        return 6.f;
    }
}

bool
MechanicsSystem::canAfford(float cost, float mana) const noexcept { return mana >= cost; }


void
MechanicsSystem::update(LevelManager& LM, Fabrica& fa,float delta,FacadeMan& FM) const noexcept{
    auto& m = LM.getSinglentonCMP<CMechanic>();
 
    auto& player = LM.getEntityByTag<TPlayer>();
    auto& state =  LM.getComponent<CState>(player);
    auto& vida =  LM.getComponent<CHealth>(player);
    auto& p =   LM.getComponent<CPhysics>(player);

    if (state.currentState == State_t::Root)  {
        if (m.currentAction == ACT_CHARGING) {
            liberatePower(m, state,vida);
            m.actionOn = true;
            // Crear el ataque
            fa.createBigShock(p.position); 
            m.currentAction = ACT_IDLE;  
        }
        m.currentAction = ACT_IDLE;
        m.actionOn = false;
        return;
    }

    auto& cc =  LM.getComponent<CCooldown>(player);
    auto& col =  LM.getComponent<CCollider>(player);
    auto& mana =  LM.getComponent<CMana>(player);
    auto& dial = LM.getComponent<CDialogue>(player);
    auto& sw = LM.getComponent<CSwitch>(player);
    //auto& iv = LM.getComponent<CInventory>(player);



        switch (m.currentAction)
        {
        case ACT_SHOOT:
            if ( !m.actionOn && cc[CooldownType::Shoot].isReady() && canAfford(m.shoot.manaCost, mana.currentMana)){
                cc[CooldownType::Shoot].reset();
                p.orientation =  FM.getFacade()->GetMouseCastRay(p.position);
                // Actualizar mana
                mana.currentMana -= m.shoot.manaCost;
                mana.regenFactor = m.shoot.manaCost * m.shoot.regenPerct;
                mana.accumulated_dt = 0;
                auto const& col = LM.getComponent<CCollider>(player);
                //LM.emit(FireBulletEvent{});
                fa.createBullet(PHY::calcPos(p, col)
                    , p.orientation
                    , 90.f
                    , 10
                    , 0
                    , 0);
                cc[CooldownType::Shoot].reset();
                m.currentAction = ACT_IDLE;

                    
            }
            
            break;
        
        case ACT_BARRIER:
            if ( !m.actionOn &&  cc[CooldownType::Shield].isReady() && canAfford(m.barrier.manaCost, mana.currentMana) ) {
                m.actionOn = true;
                p.orientation =  FM.getFacade()->GetMouseCastRay(p.position);
                // Actualizar mana
                mana.currentMana -= m.barrier.manaCost;
                mana.regenFactor = m.barrier.manaCost* m.barrier.regenPerct;
                mana.accumulated_dt = 0;
                // Crear el escudo
                LM.emit(PlayerShieldEvent{});
                auto position = calcPos(p,2*col.radius);
                fa.createShield(position
                                ,   CollMath::calculateOBB(position,1.5f,9,6,p.orientation) 
                                ,   1.5f
                                ,   9
                                ,   6  
                                ,   p.orientation
                                );
                cc[CooldownType::Shield].reset();
                m.currentAction = ACT_IDLE;
                
            }
            break;
        case ACT_SHOCK:
            if ( !m.actionOn && cc[CooldownType::Bscattack].isReady() && canAfford(m.shock.manaCost,mana.currentMana )) {
                m.actionOn = true;
                p.orientation =  FM.getFacade()->GetMouseCastRay(p.position);

                // actualizar mana
                mana.currentMana -= m.shock.manaCost;
                mana.regenFactor = m.shock.manaCost * m.shock.regenPerct;
                mana.accumulated_dt = 0;
                // Crear el ataque
                auto position = calcPos(p,2*col.radius);
                fa.createShockAttk(position
                                ,   CollMath::calculateOBB(position,5,2,5,p.orientation) 
                                ,   5
                                ,   2
                                ,   5
                                ,   p.orientation
                                );
                // Actualizamos la accion para que no se ejecute en bucle
                LM.emit(PlayerAttackEvent{});
                cc[CooldownType::Bscattack].reset();
                m.currentAction = ACT_IDLE;
            }
            break;
        case ACT_BIGSHOCK:
            m.actionOn = true;
            // Crear el ataque
            fa.createBigShock(p.position); 
            m.currentAction = ACT_IDLE;            
            break;

        case ACT_DASH:
            if ( !m.actionOn && cc[CooldownType::Dash].isReady() && canAfford(m.dash.manaCost,mana.currentMana)) {
                // Actualizar mana
                mana.currentMana -= m.dash.manaCost;
                mana.regenFactor = m.dash.manaCost * m.dash.regenPerct;
                mana.accumulated_dt = 0;   
                LM.emit(PlayerDashEvent{});
                // Calcular la posicion del dash
                p.position = doDash(LM,p,col);   
                cc[CooldownType::Dash].reset();
                m.currentAction = ACT_IDLE;
            }
            break;

        case ACT_CHARGING:
            
            if (m.chargingTime >= 0.5f && !m.isCharged) {
                LM.emit(PlayerChargedEvent{});
                m.isCharged = true;
            }

            m.chargingTime += delta;

            if ( canAfford(m.bigShock.manaCost, mana.currentMana) ) {
                if ( m.chargingTime >= 0.5f ) {
                    // Actualizar el mana
                    mana.currentMana -= m.bigShock.manaCost;
                    mana.regenFactor = m.bigShock.manaCost * m.bigShock.regenPerct;
                    mana.accumulated_dt = 0;   
                    // Aplicar slow
                    state.currentState = State_t::Slow;
                    state.duration = 10.f;
                    state.slowAmount = 0.1f;
                    // Aplicar reduccion de daño
                    vida.damageReduction = 0.5f;
                    m.charged = true;
                }
            }else{
                liberatePower(m,state,vida);
            } 
            
            break;

        case ACT_RELEASE: 
            liberatePower(m,state,vida); 
            LM.emit(PlayerReleaseEvent{});
            break;
            
        case ACT_INTERACT:
            std::cout << "Interactuamos...\n";
            if( m.seenByNPC || m.seenBySign ){
                if(!dial.dialogueOn){
                    dial.dialogueOn = true;
                }
                else{
                    dial.passDial = true;
                }
            }
            if(m.seenBySwitch){
                sw.activateSwitch = true;
            }

            if(m.seenByLckdDoor){
                std::cout << "Con una puerta...\n";
                m.moveLckdDoor = true;
            }

            if(m.seenByChest){
                m.getItemChest = true;
            }
            m.currentAction = ACT_IDLE;

            break;

        case ACT_PREVOPTION:
            dial.prevOpt = true;

            m.currentAction = ACT_IDLE;
            break;

        case ACT_NEXTOPTION:
            dial.nextOpt = true;

            m.currentAction = ACT_IDLE;
            break;
        
        default:
            break;
        }

        



}