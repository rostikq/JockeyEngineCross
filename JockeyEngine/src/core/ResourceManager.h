//
// Created by rostikq on 6/7/2026.
//

#ifndef JOCKEYENGINECROSS_RESOURCEMANAGER_H
#define JOCKEYENGINECROSS_RESOURCEMANAGER_H

#include <iostream>
#include <JEngineDLL.h>
#include <map>
#include <memory>
#include <utility>

#include "Logger.h"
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
            AddResource(std::make_shared<T>(std::forward<Args>(args)...));
        }

        void AddResource(const std::string& name, std::shared_ptr<IResource> resource) {
            if (m_resources.find(name) != m_resources.end()) {
                Logger::Log("[ResourceManager] Resource already exists: ", name);
                return;
            }
            m_resources[name] = std::move(resource);
            Logger::Log("[ResourceManager] Resource added: " , name );
        }

        template<typename T>
        std::shared_ptr<T> GetResource(const std::string& name) {
            if (m_resources.find(name) == m_resources.end()) {
                Logger::Log("[ResourceManager] Resource " , name , " has been not found");
                return nullptr;
            }
            return std::dynamic_pointer_cast<T>(m_resources[name]);
        }


    };
}


#endif //JOCKEYENGINECROSS_RESOURCEMANAGER_H