#pragma once
#include <vector>
#include <memory>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "tnode.h"

struct SceneTree{
    using value_type        = std::unique_ptr<TNode, TNode::Deleter>;
    using NodeStorage_t     = std::vector<value_type>;
    using MemoryStorage_t = std::unique_ptr<std::byte[]>;

    explicit SceneTree(std::size_t bytes = 131072) 
        : mem_size{bytes}, mem{std::make_unique<std::byte[]>(mem_size)} {
        ptr_reserved = mem.get() + mem_size;
    }

    void run() noexcept {
        if (root)
            root->run(glm::mat4(1.0f));
    }

    TNode* createNode() {
        //reservo memoria
        std::size_t availableSpace = sizeof(TNode);
        void* alignedMem = ptr_reserved - sizeof(TNode);
        alignedMem = std::align(alignof(TNode), sizeof(TNode), alignedMem, availableSpace);

        if (!alignedMem) {
            throw std::bad_alloc{};
        }

        //creo el nodo en esa memoria
        ptr_reserved = static_cast<std::byte*>(alignedMem);
        auto* newNode = new (ptr_reserved) TNode{};
        ptr_reserved -= sizeof(TNode);

        nodes.emplace_back(newNode);
        return newNode;
    }

    TNode* createRootNode() {
        if (root) {
            std::cerr << "ERROR: Ya existe un nodo raíz." << std::endl;
            return root;
        }
        root = createNode();
        return root;
    }

    void appendToRoot(TNode* tn) {
        if (!root) {
            std::cerr << "ERROR: No hay nodo raíz." << std::endl;
            return;
        }
        root->addChild(tn);
    }

    void clearTree() {
        nodes.clear();  
        mem = std::make_unique<std::byte[]>(mem_size);
        ptr_reserved = mem.get() + mem_size;
        root = nullptr;  
    }

    private:
        std::size_t     mem_size;
        MemoryStorage_t mem;
        std::byte*      ptr_reserved;
        NodeStorage_t   nodes;
        TNode*          root{nullptr};
};