#pragma once
#include <vector>
#include <initializer_list>
#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "./entities/tentitie.h"

struct TNode{
    using ValueType     = TNode*;
    using ContainerType = std::vector<ValueType>;

    struct Deleter{ 
        void operator()(TNode* n) { 
            n->~TNode(); 
        } 
    };

    TNode() = default;
    
    virtual ~TNode(){
        for (TNode* child : children) {
            if (child) {
                child->~TNode();
            }
        }
    };

    template<typename T>
    void setEntity(std::unique_ptr<T> e) {
        this->entity = std::move(e);
    }

    TNode(const TNode&) = delete;
    TNode(TNode&&) = delete;
    TNode& operator=(const TNode&) = delete;
    TNode& operator=(TNode&&) = delete;

    void run(glm::mat4 parentTransform) noexcept;

    void setPos(glm::vec3);
    void setRot(glm::vec3);
    void setScl(glm::vec3);

    glm::vec3 getPos() const;
    glm::vec3 getRot() const;
    glm::vec3 getScl() const;

    void setTransform(glm::mat4);
    glm::mat4 getTransform() const;

    void addChild(TNode* child);

    private:
        glm::mat4 calcTransform();
        
        ContainerType children;
        std::unique_ptr<TEntity> entity;
        glm::vec3 pos{}, rot{}, scl{1.0f, 1.0f, 1.0f};
        glm::mat4 transform{1.0f};
        bool hasTransform{false};
};