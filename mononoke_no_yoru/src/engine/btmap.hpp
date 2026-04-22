#pragma once
#include <vector>
#include <cstdint>
#include <stdexcept>
#include <cassert>

template<typename DataType, std::size_t Capacity = 16>
struct BTMap {
    using value_type    = DataType;
    using index_type    = std::uint32_t;
    using gen_type      = index_type;
    using key_type      = struct { index_type id; gen_type gen; };
    using iterator      = typename std::vector<value_type>::iterator;
    using const_iterator = typename std::vector<value_type>::const_iterator;

    explicit BTMap() { reserve(Capacity); }

    [[nodiscard]] std::size_t size()     const noexcept { return size_; }
    [[nodiscard]] std::size_t capacity() const noexcept { return data_.size(); }
    
    [[nodiscard]] key_type push_back(value_type&& newVal) {
        auto reservedid = allocate();
        auto& slot = indices_[reservedid];
        data_[slot.id] = std::move(newVal);
        erase_[slot.id] = reservedid;
        return { reservedid, slot.gen };
    }
    
    [[nodiscard]] key_type push_back(value_type const& newVal) {
        return push_back(value_type{newVal});
    }
    
    void clear() noexcept { freelist_init(); }
    
    bool erase(key_type key) noexcept {
        if (!is_valid(key)) return false;
        free(key);
        return true;
    }
    
    [[nodiscard]] bool is_valid(key_type key) const noexcept {
        return key.id < indices_.size() && indices_[key.id].gen == key.gen;
    }
    
    [[nodiscard]] iterator begin() noexcept { return data_.begin(); }
    [[nodiscard]] iterator end() noexcept { return data_.begin() + size_; }
    [[nodiscard]] const_iterator cbegin() const noexcept { return data_.cbegin(); }
    [[nodiscard]] const_iterator cend() const noexcept { return data_.cbegin() + size_; }
    
    [[nodiscard]] DataType& operator[](key_type key) noexcept {
        assert(is_valid(key));
        return data_[indices_[key.id].id];
    }
    
    [[nodiscard]] const DataType& operator[](key_type key) const noexcept {
        assert(is_valid(key));
        return data_[indices_[key.id].id];
    }

private:
    [[nodiscard]] index_type allocate() {
        if (freelist_ == index_type(-1)) {
            expand();
        }
        auto slotid = freelist_;
        freelist_ = indices_[slotid].id;
        auto& slot = indices_[slotid];
        slot.id = size_;
        slot.gen = generation_++;
        ++size_;
        return slotid;
    }
    
    void free(key_type key) noexcept {
        assert(is_valid(key));
        auto& slot = indices_[key.id];
        auto dataid = slot.id;
        slot.id = freelist_;
        freelist_ = key.id;
        slot.gen = generation_;
        
        if (dataid != size_ - 1) {
            data_[dataid] = std::move(data_[size_ - 1]);
            erase_[dataid] = erase_[size_ - 1];
            indices_[erase_[dataid]].id = dataid;
        }
        --size_;
        ++generation_;
    }
    
    void freelist_init() noexcept {
        size_ = 0;
        generation_ = 0;
        indices_.clear();
        data_.clear();
        erase_.clear();
        freelist_ = index_type(-1);
    }
    
    void expand() {
        std::size_t newCapacity = data_.size() ? data_.size() * 2 : 16;
        reserve(newCapacity);
    }
    
    void reserve(std::size_t newCapacity) {
        indices_.resize(newCapacity);
        data_.resize(newCapacity);
        erase_.resize(newCapacity);
        for (index_type i = size_; i < newCapacity; ++i) {
            indices_[i].id = i + 1;
        }
        indices_.back().id = index_type(-1);
        freelist_ = size_;
    }
    
    index_type size_{};
    index_type freelist_{};
    gen_type generation_{};
    std::vector<key_type> indices_;
    std::vector<value_type> data_;
    std::vector<index_type> erase_;
};
