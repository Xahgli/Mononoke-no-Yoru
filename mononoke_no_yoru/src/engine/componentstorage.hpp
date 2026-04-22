#pragma once

#include "../game/utils/tipelist.hpp"
#include "slotmap.hpp"
#include <cstddef>
#include <cstdint>
#include <tuple>

namespace EterGE{

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // select_smallest_mask_type
    //  Seleciona el tipo de dato mas pequeño necesario para poder representar todos los tipos del TypeList
    //  hasta los 64 bytes
    //
    template <typename LIST>
    using select_smallest_mask_type_t =
        MP::IFT_t<(LIST::size() <= 8), std::uint8_t,
            MP::IFT_t<(LIST::size() <= 16), std::uint16_t,
                MP::IFT_t<(LIST::size() <= 32), std::uint32_t,
                    std::uint64_t
                >
            >
        >;


    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // common_cmps_tags_traits
    //      Otorga informacion de los tags/componentes proporciona acceso al size() de la lista
    //      y para cada tipo, su id() y mask()
    //
    template <typename LIST>
    struct common_cmps_tags_traits {
        static_assert(LIST::size() <= 64, "ERROR: Maxium of 64 bits for CMPS/TAGS");
        using mask_type = select_smallest_mask_type_t<LIST>;

        consteval static uint8_t        size() noexcept { return LIST::size(); } 
        template <typename TAG>
        consteval static uint8_t        id() noexcept { 
            static_assert(LIST::template contains<TAG>());
            return LIST::template pos<TAG>();
        }
        template <typename... TAGS>
        consteval static mask_type      mask() noexcept { return ( 0z | ... | (1z << id<TAGS>())); }
    };

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Components and Tags traits
    //  Traits especificos para los componentes y tags, deriva de common_cmps_tags_traits
    //
    template <typename TAGS>
    struct tags_traits : common_cmps_tags_traits<TAGS> {};
    template <typename CMPS>
    struct component_traits : tags_traits<CMPS> {};
    


    template <typename CMPLIST, typename TAGLIST, std::size_t Capacity = 10>
    struct ComponentStorage {
        using cmpinfo       = component_traits<CMPLIST>;
        using taginfo       = tags_traits<TAGLIST>;
        template <typename T>
        using to_slotmap    = Slotmap<T, Capacity>;
        using cmps_slotmap  = MP::replace_cmps_t<to_slotmap,CMPLIST>;
        using storage_type  = MP::replace_t<std::tuple, cmps_slotmap>;


        template <typename CMP>
        [[nodiscard]] constexpr auto& getStorage() noexcept { 
            constexpr auto id { cmpinfo::template id<CMP>() };
            return std::get< id >(componentsTuple_);  
        }

    private:
        storage_type componentsTuple_{};
    };
};