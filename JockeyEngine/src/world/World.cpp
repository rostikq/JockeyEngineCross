//
// Created by rostikq on 6/8/2026.
//

#include "World.h"

#include <ranges>

#include "Camera.h"
#include "IRenderable.h"
#include "IUpdatable.h"

namespace JE {
    World::World(PhysicsSystem &physicsSystem) : m_physicsSystem(physicsSystem) {

    }

    void World::Render(Camera &camera) {
        RenderContext ctx;
        ctx.projectionMatrix = camera.GetProjectionMatrix();
        ctx.viewMatrix = camera.GetViewMatrix();
        ctx.time = m_elapsedTime;

        for (auto &entity: m_entities | std::views::values) {
            if (auto* renderable = dynamic_cast<IRenderable*>(entity.get())) {
                renderable->Render(ctx);
            }
        }
    }

    void World::Update(double deltaTime) {
        { m_elapsedTime += deltaTime; }
        for (auto& entity: m_entities | std::views::values) {
            for (auto& component : entity.get()->GetComponents()) {
                component->Initialize();
                component->Update(deltaTime);
            }
            if (auto* updatable = dynamic_cast<IUpdatable*>(entity.get())) {
                updatable->Update(deltaTime);
            }
        }
    }
}
