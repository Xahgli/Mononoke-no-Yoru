#pragma once
 
 #include <vector>
 #include <memory>
 #include "resource.h"
 #include "rmesh.h"
 #include "rtexture.h"
 #include "../../../engine/render/rendertypes.h"
 #include "../../../game/utils/routeMan.hpp"
 
 struct ResourceMan{
 
    std::vector<std::shared_ptr<Resource>> resources{};

    template<typename T>
    std::shared_ptr<T> getResource(std::string const& path) {
        static_assert(std::is_base_of_v<Resource, T>, "T must be a subclass of Resource");

        std::shared_ptr<T> newRes = std::dynamic_pointer_cast<T>(searchResource(path));

        if (!newRes) {
            newRes = std::make_shared<T>(path);
            if(newRes){
                newRes->setName(path);
                resources.push_back(newRes);
            }
        }

        return newRes;
    }

    std::shared_ptr<Resource> searchResource(std::string path){
        for(auto r : resources){
            if(r->getName() == path){
                return r;
            }
        }

        return {};
    }

    void freeAll(){
        this->resources.clear();
    }

    void freeMeshes(){
        resources.erase(
            std::remove_if(resources.begin(), resources.end(),
                [](const std::shared_ptr<Resource>& res) {
                    return std::dynamic_pointer_cast<ResourceMesh>(res) != nullptr;
                }),
            resources.end()
        );
    }

    void freeTextures(){
        resources.erase(
            std::remove_if(resources.begin(), resources.end(),
                [](const std::shared_ptr<Resource>& res) {
                    return std::dynamic_pointer_cast<ResourceTexture>(res) != nullptr;
                }),
            resources.end()
        );
    }
};