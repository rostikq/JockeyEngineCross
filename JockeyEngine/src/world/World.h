//
// Created by rostikq on 6/8/2026.
//

#ifndef JOCKEYENGINECROSS_WORLD_H
#define JOCKEYENGINECROSS_WORLD_H

#include <JEngineDLL.h>
#include <map>

#include "DirectionalLight.h"
#include "Entity.h"
#include "core/physics/PhysicsSystem.h"

namespace JE {
    class Camera;

    class JE_API World {
    private:
        World(const World&) = delete;
        World& operator=(const World&) = delete;

        size_t m_addEntityId = 0;
        std::map<size_t, std::shared_ptr<Entity> > m_entities;
        std::map<std::string, size_t> m_labelIdDictionary;

        PhysicsSystem& m_physicsSystem;

        double m_elapsedTime = 0;
        DirectionalLight m_directionalLight;
    public:
        World(PhysicsSystem& physicsSystem);
        ~World() = default;


        void AddEntity(std::shared_ptr<Entity> entity) {
            entity->id = m_addEntityId;
            m_entities[m_addEntityId++] = entity;
            std::cout << "[World] Added entity with id: " << entity->id << std::endl;
        }

        void AddEntityLabeled(std::shared_ptr<Entity> entity, std::string label) {
            AddEntity(entity);
            m_labelIdDictionary[label] = entity->id;
        }

        template <typename T, typename... Args>
        std::weak_ptr<T> CreateEntity(Args&&... args) {
            auto entity = std::make_shared<T>(std::forward<Args>(args)...);
            AddEntity(entity);
            return entity;
        }

        template <typename T, typename... Args>
        std::weak_ptr<T> CreateEntityLabeled(std::string label,Args&&... args) {
            auto entity = std::make_shared<T>(std::forward<Args>(args)...);
            AddEntityLabeled(entity, label);
            return entity;
        }

        template <typename T>
        std::weak_ptr<T> GetEntity(size_t id) {
            if (!m_entities.contains(id)) return std::weak_ptr<T>();
            return std::dynamic_pointer_cast<T>(m_entities[id]);
        }

        std::weak_ptr<Entity> GetEntity(size_t id) {
            if (!m_entities.contains(id)) return std::weak_ptr<Entity>();
            return  std::weak_ptr(m_entities[id]);
        }

        void RemoveEntity(const std::shared_ptr<Entity>& entity) {
            int id = entity->id;
            RemoveEntity(id);
        }

        void RemoveEntity(size_t id) {
            if (m_entities.contains(id)) {
                std::cout << "[World] Removed entity with id: " << id << std::endl;
            }
            m_entities.erase(id);
            for (auto& [label, entityId] : m_labelIdDictionary) {
                if (entityId == id) {
                    m_labelIdDictionary.erase(label);
                    break;
                }
            }
        }

        PhysicsSystem& GetPhysicsSystem() { return  m_physicsSystem; }

        void RemoveAllEntities() {
            m_entities.clear();
            m_labelIdDictionary.clear();
        }

        void Initialize();

        void Update(double deltaTime);

        void Render(Camera& camera);
    };
}


#endif //JOCKEYENGINECROSS_WORLD_H