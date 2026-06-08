//
// Created by user on 6/7/2026.
//

#ifndef JOCKEYENGINECROSS_RESOURCEMANAGER_H
#define JOCKEYENGINECROSS_RESOURCEMANAGER_H

#include <iostream>
#include <JEngineDLL.h>
#include <map>
#include <memory>
#include <utility>

#include "resource/IResource.h"

namespace JE {
    class JE_API ResourceManager {
    private:
        std::map<std::string ,std::shared_ptr<IResource>> m_resources;

        ResourceManager();
        ~ResourceManager();

    public:

        static ResourceManager& GetInstance() {
            static ResourceManager instance;
            return instance;
        }

        template<typename T, typename... Args>
        void LoadResource(const std::string& name, Args&&... args) {
            if (m_resources.find(name) != m_resources.end()) {
                std::cout << "[ResourceManager] Resource already exists: " << name << std::endl;
                return;
            }
            m_resources[name] = std::make_shared<T>(std::forward<Args>(args)...);
        }

        void AddResource(const std::string& name, std::shared_ptr<IResource> resource) {
            m_resources[name] = std::move(resource);
        }

        template<typename T>
        std::shared_ptr<IResource> GetResource(const std::string& name) {
            if (m_resources.find(name) == m_resources.end()) {
                std::cout << "[ResourceManager] Resource not found: " << name << std::endl;
                return nullptr;
            }
            return m_resources[name];
        }


    };
}


#endif //JOCKEYENGINECROSS_RESOURCEMANAGER_H