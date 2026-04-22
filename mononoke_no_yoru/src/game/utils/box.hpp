#pragma once
#include <concepts>

template <typename Data_t>
concept Numerical = std::integral<Data_t> || std::floating_point<Data_t>;

template <Numerical Data_t>
struct Box_t{
    constexpr Data_t   xleft() const noexcept { return x;         }
    constexpr Data_t  xright() const noexcept { return x+w-1;     }
    constexpr Data_t     yup() const noexcept { return z;         }
    constexpr Data_t   zdown() const noexcept { return z+h-1;     }
    constexpr Data_t xcenter() const noexcept { return x+(w-1)/2; }
    constexpr Data_t ycenter() const noexcept { return z+(h-1)/2; }

    Data_t x { 0 }, y { 0 }, z { 0 };
    Data_t w { 0 }, h { 0 }, d { 0 };
};