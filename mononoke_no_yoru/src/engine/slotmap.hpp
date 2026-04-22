#pragma once
#include <array>
#include <cstdint>
#include <stdexcept>
#include <cassert>

template<typename DataType,std::size_t Capacity >
struct Slotmap {
    using value_type    = DataType;
    using index_type    = std::uint32_t;
    using gen_type      = index_type;
    using key_type      = struct { index_type id; gen_type gen; };
    using iterator      = value_type*;
    using const_iterator      = value_type const*;

    constexpr explicit Slotmap() { clear(); } 

    [[nodiscard]] constexpr std::size_t size()        const noexcept { return  size_; };
    [[nodiscard]] constexpr std::size_t capacity()    const noexcept { return Capacity; };
    [[nodiscard]] constexpr key_type    push_back(value_type&& newVal) {
        auto reservedid = allocate();
        auto& slot = indices_[reservedid];
        // Move data
        data_[slot.id] = std::move(newVal);
        erase_[slot.id] = reservedid;
        // Key for the user
        key_type key = { slot };
        key.id = reservedid;

        return key;
    }
    [[nodiscard]] constexpr key_type    push_back(value_type const& newVal) { 
        return push_back( value_type {newVal} ); 
    }
    constexpr void clear() noexcept { freelist_init(); }

    constexpr bool erase(key_type key) noexcept {
        if ( !is_valid(key) ) return false;

        free(key);

        return true;
    }
    [[nodiscard]] constexpr bool is_valid(key_type key) const noexcept {
        if ( key.id >= Capacity
            || indices_[key.id].gen != key.gen) 
            return false;
        return true;
    }
    [[nodiscard]] constexpr iterator begin() noexcept { return data_.begin(); }
    [[nodiscard]] constexpr iterator end() noexcept { return  data_.begin() + size_; }
    [[nodiscard]] constexpr const_iterator cbegin() noexcept { return data_.cbegin(); }
    [[nodiscard]] constexpr const_iterator cend() noexcept { return  data_.cbegin() + size_; }
    [[nodiscard]] constexpr DataType& operator[](key_type const key) noexcept {
        assert(is_valid(key));
        return data_[indices_[key.id].id];
    }
    [[nodiscard]] constexpr DataType const& operator[](key_type const key) const noexcept {
        assert(is_valid(key));
        return data_[indices_[key.id].id];
    }

private:
    [[nodiscard]] constexpr index_type allocate() {

        if (size_ >= Capacity) throw std::runtime_error("ERROR: SlotMap capacity overtaken");
        assert(freelist_ < Capacity);

        //  Reserve
        auto slotid = freelist_;
        freelist_ = indices_[slotid].id; // Freelist -> frist free
        // Init slot
        auto& slot = indices_[slotid];
        slot.id = size_;
        slot.gen = generation_;

        ++size_;
        ++generation_;
        return slotid;
    }
    constexpr void free(key_type key) noexcept {
        assert(is_valid(key));
        // Update freelist
        auto& slot  = indices_[key.id];
        auto dataid = slot.id;  // Save id of data slot to check if it is last or not
        slot.id     = freelist_;
        freelist_   = key.id;
        slot.gen    = generation_;
        // Copy data to free slot?
        if (dataid != size_ -1){
            // data slot is not last, copy last here
            data_[dataid]  = data_[size_ - 1];
            erase_[dataid] = erase_[size_ - 1];
            indices_[erase_[dataid]].id = dataid;

        }
        // update size
        --size_;
        ++generation_;
    }
    constexpr void freelist_init() noexcept {
        for(index_type i{}; i < indices_.size(); ++i) {
            indices_[i].id = i+1;
        }
        freelist_ = 0;
    }
    index_type                       size_{};
    index_type                       freelist_{};
    gen_type                         generation_{};
    std::array<  key_type, Capacity> indices_{};
    std::array<value_type, Capacity> data_{};
    std::array<index_type, Capacity> erase_{};

};