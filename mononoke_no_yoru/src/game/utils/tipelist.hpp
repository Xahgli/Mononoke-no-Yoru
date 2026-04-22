#pragma once

#include <cstdint>
#include <type_traits>
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Metafunciones: permiten realizar acciones en tiempo de compilacion entre estas funciones tenemos:
//                      - IS_SAME: a partir de dos tipos <T1,T2> devuelve true o false en funcion de si son el mismo tipo o no
//                      - NTH_TYPE: a partir de de un indice y una lista de typnames <std::size_t N, TS...> devuelve el tipo que ocupa la poscion N en la lista de tipos TS
//                      - POS_TYPE: similar a NTH_TYPE pero en este caso en vez de un indice pasamos un typename, y nos devolvera la posicion que ocupa este en la lista de tipos TS
//                      - IFT: metafuncion condicional ternaria, a partir de <condicion(true | false), typename T1, typename T2> devuelve T1 si la condicon se cumple, T2 en caso contraio
//                      - REPLACE: a partir de un tipo y un TypeList  <typename <template> class New,TypeList.. TS> de tipos se genera un nuevo tipo tal que: New<Ts...>
//                      - REPLACE_CMPS: metafuncion diseñada para sustitur una typelis<CMP1,CMP2,CMP3...> por TypeList< Slotmap<CMP1>, Slotmap<CMP2>, Slotmap<CMP3> >...  
namespace MP{
    // CONSTANT, TRUE / FALSE TYPE
    //
    template <typename T, T VAL>
    struct constant { static constexpr T value { VAL}; };
    struct true_type :  constant<bool, true> {};
    struct false_type :  constant<bool, false> {};

    // IS_SAME
    //
    template <typename T, typename U>
    struct is_same : false_type {};
    template <typename T>
    struct is_same<T,T> : true_type {};
    template <typename T, typename U>
    constexpr bool is_same_v = is_same<T, U>::value;

    // TYPE_ID
    //
    template <typename T>
    struct type_id { using type = T; };

    // NTH_TYPE
    //
    template <std::size_t N, typename... TS>
    struct nth_type { static_assert( sizeof... (TS) != 0, "ERROR: EMPTY TYPE LIST OR OVERFLOW"); };
    template <std::size_t N, typename... TS>
    using nth_type_t = typename nth_type<N, TS...>::type;
    template <typename T, typename... TS>
    struct nth_type<0, T, TS...> : type_id < T > {};
    template <std::size_t N, typename T, typename... TS>
    struct nth_type<N, T, TS...> : type_id< nth_type_t< N-1, TS...> >{};

    // POS_TYPE
    //
    template <typename T, typename... TS>
    struct pos_type { static_assert(sizeof... (TS) != 0, "ERROR: EMPTY TYPE LIST OR OVERFLOW"); };
    template <typename T, typename... TS>
    constexpr std::size_t pos_type_v = pos_type< T, TS...>::value; 
    template <typename T, typename... TS>
    struct pos_type<T, T, TS...> : constant< std::size_t, 0 > {};
    template <typename T, typename U, typename... TS>
    struct pos_type<T, U, TS...> : constant < std::size_t, 1 + pos_type_v<T, TS...> > {};

    // IFT
    //
    template <bool Cond, typename T, typename F>
    struct IFT : type_id< F > {};
    template <typename T, typename F>
    struct IFT<true, T, F> : type_id< T > {};
    template <bool Cond, typename T, typename F>
    using IFT_t = typename IFT<Cond, T, F>::type;

    // TYPELIST
    //
    template <typename... TS> // TS = TEnemy, TPlayer, TBullet
    struct TypeList{
        consteval static std::size_t size() noexcept { return sizeof...(TS); } 
        template <typename T>
        consteval static bool contains() noexcept { return (false || ... || is_same_v<T, TS>); }

        template <typename T>
        consteval static std::size_t pos() noexcept {
            static_assert(contains<T>());
            return pos_type_v<T, TS...>;
        }
        template <std::size_t N>
        using CMP = nth_type_t<N,TS...>;

    };

    // REPLACE
    //
    template <template <typename...> class New, typename List>
    struct replace{};
    template <template <typename...> class New, typename... TS>
    struct replace<New, TypeList<TS...>> : type_id < New<TS... > >{};
    template <template <typename...> class New, typename List>
    using replace_t = typename replace<New, List>::type;

    // REPLACE_CMPS
    //
    template <template <typename> class New, typename List>
    struct replace_cmps{};
    template <template <typename> class New, typename... TS>
    struct replace_cmps<New, MP::TypeList<TS...>> : type_id <  MP::TypeList< New< TS > ... > >{};
    template <template <typename> class New, typename List>
    using replace_cmps_t = typename replace_cmps<New, List>::type;
} // namespace MP