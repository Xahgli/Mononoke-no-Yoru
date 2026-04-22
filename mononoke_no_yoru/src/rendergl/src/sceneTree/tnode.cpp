#include "tnode.h"
#include <iostream>

void TNode::run(glm::mat4 parentTransform) noexcept {
    //std::cout << "Ejecutando nodo en " << this << std::endl;

    this->transform = calcTransform();

    if (hasTransform)
        this->transform = parentTransform * calcTransform();

    if (this->entity)
        this->entity->draw(transform);

    for (const auto& child : children) {
        child->run(transform);
    }
}

void TNode::setPos(glm::vec3 p) { hasTransform = true; pos = p; }
void TNode::setRot(glm::vec3 r) { hasTransform = true; rot = r; }
void TNode::setScl(glm::vec3 s) { hasTransform = true; scl = s; }

glm::vec3 TNode::getPos() const { return pos; }
glm::vec3 TNode::getRot() const { return rot; }
glm::vec3 TNode::getScl() const { return scl; }

void TNode::setTransform(glm::mat4 t) { hasTransform = true; transform = t; }
glm::mat4 TNode::getTransform() const { return transform; }

void TNode::addChild(TNode* child) {
    if (!child) {
        std::cerr << "ERROR: Intento de agregar un nodo nulo como hijo." << std::endl;
        return;
    }
    if (child == this) {
        std::cerr << "ERROR: Intento de agregarse a sí mismo como hijo." << std::endl;
        return;
    }
    children.push_back(std::move(child));
}

glm::mat4 TNode::calcTransform() {
    return 
        glm::translate(glm::mat4(1.0f), pos) *
        glm::rotate(glm::mat4(1.0f), glm::radians(rot.x), glm::vec3(1, 0, 0)) *
        glm::rotate(glm::mat4(1.0f), glm::radians(rot.y), glm::vec3(0, 1, 0)) *
        glm::rotate(glm::mat4(1.0f), glm::radians(rot.z), glm::vec3(0, 0, 1)) *
        glm::scale(glm::mat4(1.0f), scl);
}
