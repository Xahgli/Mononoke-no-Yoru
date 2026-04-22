#pragma once
#include <vector>
#include <optional>
#include "componentstorage.hpp"

namespace EterGE{
    /////////////////////////////////////////////////////////////////////////////////////////////////////
    // ENTITY MANAGER  (Template)
    /////////////////////////////////////////////////////////////////////////////////////////////////////
    template<typename CMPLIST, typename TAGLIST, typename CMPSINGLENTON = MP::TypeList<>, std::size_t Capacity = 10>
    struct EntityManager {
        struct Entity;

        //Member types
        using cmp_storage_t     =  EterGE::ComponentStorage<CMPLIST, TAGLIST, Capacity>;
        using cmp_singleton_storage_T = MP::replace_t<std::tuple, CMPSINGLENTON>;


        /////////////////////////////////////////////////////////////////////////////////////////////////////
        // Entity Struct
        /////////////////////////////////////////////////////////////////////////////////////////////////////
        struct Entity {
            //Member Types
            template <typename T>
            using to_keytype    = Slotmap<T, Capacity>::key_type;
            using keytype_list  = MP::replace_cmps_t<to_keytype,CMPLIST>;
            using key_storage_t = MP::replace_t<std::tuple, keytype_list>;

            //---------------------------------------------------------------------------------------------------
            // addComponent<CMP> 
            //
            template <typename CMP>
            void addComponent(to_keytype<CMP> key) {
                cmp_mask |= cmp_storage_t::cmpinfo::template mask<CMP>();
                std::get< to_keytype<CMP> > ( cmp_keys ) = key; 
            }

            //---------------------------------------------------------------------------------------------------
            // addTag<TAG> 
            //
            template <typename TAG>
            void addTag() {
                tag_mask |= cmp_storage_t::taginfo::template mask<TAG>();
            }

            //---------------------------------------------------------------------------------------------------
            // eraseComponent<CMP> 
            // 
            template <typename CMP>
            void eraseComponent() {
                cmp_mask ^= cmp_storage_t::cmpinfo::template mask<CMP>();
            }

            //---------------------------------------------------------------------------------------------------
            // eraseTag<TAG> 
            // 
            template <typename TAG>
            void eraseTag() {
                tag_mask ^= cmp_storage_t::taginfo::template mask<TAG>();
            }
            //---------------------------------------------------------------------------------------------------
            // hasComponent<CMP> 
            //
            template <typename CMP>
            bool hasComponent() const noexcept {
                auto m =  cmp_storage_t::cmpinfo::template mask<CMP>();
                return (this->cmp_mask & m) == m;
            }

            //---------------------------------------------------------------------------------------------------
            // hasTag<TAG> 
            //
            template <typename TAG>
            bool hasTag() const noexcept {
                auto m = cmp_storage_t::taginfo::template mask<TAG>();
                return  (this->tag_mask & m) == m;
            }
            //---------------------------------------------------------------------------------------------------
            // getComponentKey<CMP> 
            //
            template <typename CMP>
            to_keytype<CMP> getComponentKey() const {
                if(!hasComponent<CMP>()) throw std::runtime_error("You try to get a key from a CMP, but your Entity dont have it!");
                return std::get< to_keytype<CMP> > ( cmp_keys );
            }

            //---------------------------------------------------------------------------------------------------
            // getID() 
            //
            std::size_t getID() const noexcept { return id; }

            //---------------------------------------------------------------------------------------------------
            // getCmpMask() 
            //
            cmp_storage_t::cmpinfo::mask_type getCmpMask() const noexcept { return cmp_mask; }

            //---------------------------------------------------------------------------------------------------
            // getTagMask() 
            //
            cmp_storage_t::cmpinfo::mask_type getTagMask() const noexcept { return tag_mask; }

            //---------------------------------------------------------------------------------------------------
            // operator==() Sobrecarga del operador == para poder hacer std::find 
            //
            bool operator==(Entity const& rE) const noexcept { return id == rE.id; }
            //---------------------------------------------------------------------------------------------------
            // 
            //
            static void resetID() noexcept { nextID = 1; }

        private:
            std::size_t id{nextID++};                       // Id de la entidad
            cmp_storage_t::cmpinfo::mask_type cmp_mask{};   // Mascara de los componentes que tiene
            cmp_storage_t::taginfo::mask_type tag_mask{};   // Mascara de los tags que tiene
            key_storage_t cmp_keys{};                       // tupla de las llaves de todos los posibles componentes

            inline static std::size_t nextID{1};
        };
        
        //---------------------------------------------------------------------------------------------------
        // EntityManager - Constructor -
        //
        EntityManager(std::size_t defaultsize = 100) {
            entities_.reserve(defaultsize);
        }


        
        //---------------------------------------------------------------------------------------------------
        // addComponent: añade un componente a una entidad
        //
        template <typename CMP, typename... InitTypes>
        CMP& addComponent (Entity& e, InitTypes&&... initVals) {
            // Comprobar si la entidad ya tiene el componente
            if ( e.template hasComponent<CMP>() ) throw  std::runtime_error("Try to add a component to an Entity that already have it!");
            // Añadir el componente a nuestro componenteStorage
            auto& storage = componentes_.template getStorage<CMP>();
            auto key = storage.push_back(CMP{ std::forward<InitTypes>(initVals)... });

            //Añadir a la entidad la Key del componente
            e.template addComponent<CMP>(key);
            return storage[key];
        }

        //---------------------------------------------------------------------------------------------------
        // getComponent: obtener el <CMP> de una entidad
        //
        template <typename CMP>
        CMP& getComponent (Entity const& e) {
            //Pillar el contenedor y la llave de la entidad
            auto& storage = componentes_.template getStorage<CMP>();
            auto key      = e.template getComponentKey<CMP>();

            return storage[key];
        }

        //---------------------------------------------------------------------------------------------------
        // eraseComponent: elimina un componente a una entidad
        //
        template <typename CMP>
        void eraseComponent (Entity& e) {
            // Comprobar que la entidad tenga el componente a borrar
            if( !e.template hasComponent<CMP>() ) throw std::runtime_error("You try to delete a CMP that your entity dont have!");

            // Elimina el componente de su contenodor
            auto& storage = componentes_.template getStorage<CMP>();
            auto key = e.template getComponentKey<CMP>();

            storage.erase(key);

            // Actualizar la mascara de la entidad
            e.template eraseComponent<CMP>();
        }

        //---------------------------------------------------------------------------------------------------
        // eraseTag<TAG>: Elimina un tag a la entidad 
        // 
        template <typename TAG>
        void eraseTag(Entity& e) {
            //comprobar si la entidad tiene dicho tag
            if ( !e.template hasTag<TAG>() ) throw std::runtime_error("You try to delete a TAG that your entity dont have!");

            e.template eraseTag<TAG>();
        } 

        //---------------------------------------------------------------------------------------------------
        // addTag: añade un tag a una entidad
        //
        template <typename TAG>
        void addTag(Entity& e) {
            //Comprobar si la entidad ya tiene el TAG
            if ( e.template hasTag<TAG>() ) throw std::runtime_error("Try to add a Tag to an Entity that already have it!");

            // añadir el tag
            e.template addTag<TAG>();
        }
        //---------------------------------------------------------------------------------------------------
        // addTag: añade un tag a una entidad
        //
        void resetEntityIDs() {
            Entity::resetID();
        }
        //---------------------------------------------------------------------------------------------------
        // CreateEntity: crea una nueva entidad
        //
        auto& createEntity(){ return entities_.emplace_back();}

        //---------------------------------------------------------------------------------------------------
        // getEntityByTag: devuelve una entidad con los tags pasados por template
        //
        template<typename... TAGs>
        Entity& getEntityByTag() {
            for (auto& e : entities_) {
                auto hasTAGs = (true && ... && e.template hasTag<TAGs>());
                if( hasTAGs )
                    return e;
            }
            throw std::runtime_error("No entity exists for that combinations of TAGs");
        }
        //---------------------------------------------------------------------------------------------------
        // getEntityById: devuelve una referencia a entidad que contenga la id pasada por parametro
        //
        auto getEntityById(std::size_t const tId) {
            std::optional<std::reference_wrapper<Entity>> optE;
            for (Entity& e : entities_) 
                if(e.getID() == tId) optE = e;
            
            return optE;
                    
        }

        //---------------------------------------------------------------------------------------------------
        // forAll: Llama a una funcion individualmente para cada entidad
        //
        void forall(auto&& process) {
            for(auto&e : entities_)
                process(e);
        }
        //---------------------------------------------------------------------------------------------------
        // foreachCMP: Llama a una funcion individualmente para todos los CMP del tipo pasado por template
        //
        template<typename CMP>
        void foreachCMP(auto&& process) {
            auto& cmps = componentes_.template getStorage<CMP>();
            for(auto&cmp : cmps)
                process(cmp);
        }

        //---------------------------------------------------------------------------------------------------
        // foreach: Llama a una funcion individualmente para cada entidad que cumpla la firma del sistema
        //
        template <typename CMPs, typename TAGs>
        void foreach(auto&& process) {
            foreach_impl(process, CMPs{}, TAGs{});
        }

        //---------------------------------------------------------------------------------------------------
        // foreach_pairs: Llama a una funcion por cada par de entidades que cumplan la firma del sistema
        //
        template <typename CMPs, typename TAGs1, typename TAGs2>
        void foreach_pairs(auto&& process) {
            foreach_pairs_impl(process, CMPs{}, TAGs1{}, TAGs2{});
        }

        //---------------------------------------------------------------------------------------------------
        // getSinglentonCMP: Devuelve el componente singlenton enviado por template
        //
        template <typename CMPS>
        CMPS& getSinglentonCMP() {
            return std::get < CMPS > (cmpsS_);
        }
        //---------------------------------------------------------------------------------------------------
        // createEmptyEntity: Devuelve una entidad vacia que no forma parte del vector principal
        //
        Entity createEmptyEntity() { return Entity{}; }

        //---------------------------------------------------------------------------------------------------
        // addEntity: Añade la entidad pasada por parametro al vector de entidades principal
        //
        void addEntity(Entity e) { entities_.push_back(e); }

        //---------------------------------------------------------------------------------------------------
        // deleteEntity(): Elimina la entidad pasada por parametro, incluyendo, si los tiene, todos sus CMPs
        //
        void deleteEntity(Entity& e) {
            // Usar recursividad para eliminar todos los CMPS que tenga la entidad en su mascara
            auto maskCMP = e.getCmpMask();
            deleteComponent<0>(e, maskCMP,CMPLIST{});
            // Usamos find para encontrar la posicion de la entidad en el vector
            auto it = std::find(entities_.begin(),entities_.end(),e);
            if ( it != entities_.end() ) entities_.erase(it);

        }

        void cloneEntity(Entity& e) {
            auto mask = e.getCmpMask();
            auto maskTAG = e.getTagMask();
            auto& c_e = createEntity();
            cloneCMPs<0>(c_e,e,mask,CMPLIST{});
            cloneTAGs<0>(c_e,maskTAG,TAGLIST{});
        }

        std::size_t capacity() { return entities_.capacity(); }
    private:
        //---------------------------------------------------------------------------------------------------
        // cloneCMPs(): A partir de la mascara de componentes de 1 entidad crea los mismos componentes para la entidad pasada
        //
        template <std::size_t I, typename Mask, typename... TAGs>
        void cloneTAGs(Entity& , Mask , MP::TypeList<TAGs...>) {

        }

        //---------------------------------------------------------------------------------------------------
        // cloneCMPs(): A partir de la mascara de componentes de 1 entidad crea los mismos componentes para la entidad pasada
        //
        template <std::size_t I, typename Mask, typename... CMPs>
        void cloneCMPs(Entity& e,Entity& o_e, Mask mask, MP::TypeList<CMPs...>) {
            if (mask & (1 << I)) {
                using CMP = typename MP::TypeList<CMPs...>::template CMP<I>;
                addComponent<CMP>(e,getComponent<CMP>(o_e));
            }
            if constexpr (I + 1 < sizeof...(CMPs))
                cloneCMPs<I+1>(e,o_e,mask,MP::TypeList<CMPs...>{});
        }
        template <std::size_t I, typename Mask, typename... CMPs>
        void deleteComponent(Entity& e, Mask mask, MP::TypeList<CMPs...>) {
            if (mask & (1 << I)) {
                using CMP = typename MP::TypeList<CMPs...>::template CMP<I>;
                eraseComponent<CMP>(e);
            }
            if constexpr (I + 1 < sizeof...(CMPs))
                deleteComponent<I+1>(e,mask,MP::TypeList<CMPs...>{});
        }

        template <typename... CMPs, typename... TAGs>
        void foreach_impl(auto&& process, MP::TypeList<CMPs...>, MP::TypeList<TAGs...>) {
            for (auto& e : entities_) {
                auto hasCMPs = (true && ... && e.template hasComponent<CMPs>());
                auto hasTAGS = (true && ... && e.template hasTag<TAGs>());
                if ( hasCMPs && hasTAGS ) {
                    process(e, getComponent<CMPs>(e)...);
                }
            }
        }

        template <typename... CMPs, typename... TAGs1, typename... TAGs2>
        void foreach_pairs_impl(auto&& process, MP::TypeList<CMPs...>, MP::TypeList<TAGs1...>, MP::TypeList<TAGs2...>) {
            for (size_t i = 0; i < entities_.size(); ++i) {
                Entity& e1 = entities_[i];

                // Verificar si e1 tiene los componentes y tags requeridos
                bool hasCMPs1 = (true && ... && e1.template hasComponent<CMPs>());
                bool hasTAGS1 = (true && ... && e1.template hasTag<TAGs1>());
                if (!(hasCMPs1 && hasTAGS1)) {
                    continue;
                }
                for (size_t j = 0;j < entities_.size(); ++j) {
                    Entity& e2 = entities_[j];

                    // Verificar si e2 tiene los componentes y tags requeridos
                    bool hasCMPs1 = (true && ... && e2.template hasComponent<CMPs>());
                    bool hasTAGS2 = (true && ... && e2.template hasTag<TAGs2>());
                    if (!(hasCMPs1 && hasTAGS2)) continue;
                    // Llamamos a la funcion con ambas entidades y sus respectivos componentes
                    if ( e1.getID() == e2.getID() ) continue;
                    process(e1, getComponent<CMPs>(e1)..., e2, getComponent<CMPs>(e2)... );
                }
            }
        }
        std::vector<Entity>     entities_{};        // entidades
        cmp_storage_t           componentes_{};     // componentes
        cmp_singleton_storage_T cmpsS_{};           // Singletoncmps
    };
}   // namespace EterGE