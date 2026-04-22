#pragma once
#include "entityman.hpp"
#include "../game/types.hpp"
#include "eventman.hpp"
#include <stack>

namespace EterGE{
    template<typename CMPLIST, typename TAGLIST, typename CMPSINGLENTON = MP::TypeList<>, std::size_t Capacity = 10>
    struct LevelManager{ 
        using EntityManager_t   = EntityManager<CMPLIST,TAGLIST,CMPSINGLENTON,Capacity>;
        using Entity            = EntityManager_t::Entity;

    //----------------------------------------------------------------------------
    // Metodos fachada de EntityManager
    //----------------------------------------------------------------------------
        template <typename CMP, typename... InitTypes>
        CMP& addComponent (Entity& e, InitTypes&&... initVals) { return EM.template addComponent<CMP>(e,initVals...); }
        
        template <typename CMP>
        CMP& getComponent (Entity const& e) { return EM.template getComponent<CMP>(e); }

        template <typename CMP>
        void eraseComponent (Entity& e) { EM.template eraseComponent<CMP>(e); }

        template <typename TAG>
        void eraseTag(Entity& e) { EM.template eraseTag<TAG>(e); }

        template <typename TAG>
        void addTag(Entity& e) { EM.template addTag<TAG>(e); }

        auto& createEntity(){ return EM.createEntity(); }

        auto createEmptyEntity(){ return EM.createEmptyEntity(); }

        template<typename... TAGs>
        Entity& getEntityByTag() { return EM.template getEntityByTag<TAGs...>(); }

        auto getEntityById(std::size_t const tId) { return EM.getEntityById(tId); }

        void forall(auto&& process) { EM.forall(process); }

        template <typename CMPs, typename TAGs>
        void foreach(auto&& process) { EM.template foreach<CMPs,TAGs>(process); }

        template <typename CMPs, typename TAGs1, typename TAGs2>
        void foreach_pairs(auto&& process) { EM.template foreach_pairs<CMPs,TAGs1,TAGs2>(process); }

        template <typename CMPS>
        CMPS& getSinglentonCMP() { return EM.template getSinglentonCMP<CMPS>(); }

        template<typename CMP>
        void foreachCMP(auto&& process) { EM.template foreachCMP<CMP>(process); }

        //----------------------------------------------------------------------------
        // Metodos propios
        //----------------------------------------------------------------------------
        // Añade la id pasada por paramatro a la pila de ids a borrar
        void addEntity2Delete(std::size_t const eID) { 
            if ( eID == 1 ) std::cout << "No puedes borrar la entidad 1" << std::endl;
            else toBeDeleted.push(eID);
            toBeDeleted.push(eID); }
        // Añade la id pasada por paramatro a la pila de ids a clonar
        void addEntity2Clone(std::size_t const eID) { toBeClone.push(eID); }
        // Suscribirse al evento pasado por template con la funcion callback pasada por parametro
        template<typename EventType>
        auto suscribirse(std::function<void(const EventType&)> callback) { return eventMan.subscribe<EventType>(callback); }
        // Eliminar una funcion landa asociada a un event
        template<typename EventType>
        void unsuscribe(EventManager::ListenerID id) { eventMan.unsubscribe<EventType>(id); }
        // Emitir un evento y ejecutar todas las funciones callbacks asociadas a el
        template<typename EventType>
        void emit(const EventType& event, EventScope scope = EventScope::LOCAL) { eventMan.emit<EventType>(event,scope); }

        std::size_t entitysCapacity() { return EM.capacity(); }
        // Devolver la pila de las entidades a crear
        std::stack<Entity>& getStack() { return toBeCreated; }

        void resetEntityIDs() { EM.resetEntityIDs(); }


        void update() { deleteEntitys(); cloneEntitys(); createEntitys();  eventMan.cleanUp(); }
    private:
        // Funcion que itera hasta vaciar la pila clonando las entidades que haya
        void cloneEntitys(){
            while ( !toBeClone.empty() ) {
                auto id = toBeClone.top();
                auto e_opt =  EM.getEntityById(id);
                if( e_opt ){
                    EM.cloneEntity(*e_opt);
                } 
                toBeClone.pop();
            }
        }
        // Funcion que itera hasta vaciar la pila eliminando las entidades que haya
        void deleteEntitys(){
            while ( !toBeDeleted.empty() ) {   
                auto id = toBeDeleted.top();
                auto e_opt =  EM.getEntityById(id);
                if( e_opt ){
                    emit(EntityDeath{id});

                    EM.deleteEntity(*e_opt);
                } 
                toBeDeleted.pop();
            }
        }
        // Funcion que itera hasta vaciar la pila añadiendo las entidades que tenga en el vector principal del EM
        void createEntitys() {
            while ( !toBeCreated.empty() ) {
                EM.addEntity(toBeCreated.top());
                toBeCreated.pop();
            }
        }

        EntityManager_t EM{};
        EventManager eventMan{};
        std::stack<Entity> toBeCreated {};
        std::stack<std::size_t> toBeDeleted {};
        std::stack<std::size_t> toBeClone {};

    };
}