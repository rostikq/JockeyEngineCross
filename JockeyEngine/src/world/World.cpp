//
// Created by rostikq on 6/8/2026.
//

#include "World.h"

#include <ranges>

#include "Camera.h"
#include "IRenderable.h"
#include "IUpdatable.h"
#include "core/ResourceManager.h"

namespace JE {
    World::World(PhysicsSystem &physicsSystem) : m_physicsSystem(physicsSystem),
    m_directionalLight(Vector3(0,0,0), Vector3(1,1,1), Vector3(1,1,1)){

    }

    void World::Render(Camera &camera) {
        m_directionalLight.SetPosition(camera.GetPosition());

        RenderContext ctx;

        ctx.shader = ResourceManager::GetInstance().GetResource<Shader>("default_shadowmap");
        ctx.projectionMatrix = m_directionalLight.GetProjectionMatrix();
        ctx.viewMatrix = m_directionalLight.GetViewMatrix();
        ctx.time = m_elapsedTime;
        ctx.shaderLock = true;
        ctx.lightMatrix = m_directionalLight.GetLightSpaceMatrix();
        ctx.shadowmapId = m_directionalLight.GetShadowmapId();

        glDisable(GL_CULL_FACE);
        m_directionalLight.BeginDrawShadowMap();

        for (auto &entity: m_entities | std::views::values) {
            if (entity->GetDropsShadow()) {
                if (auto* renderable = dynamic_cast<IRenderable*>(entity.get())) {
                    renderable->Render(ctx);
                }
            }
        }
        m_directionalLight.EndDrawShadowMap();

        ctx.projectionMatrix = camera.GetProjectionMatrix();
        ctx.viewMatrix = camera.GetViewMatrix();
        ctx.shader = nullptr;
        ctx.shaderLock = false;

        for (auto &entity: m_entities | std::views::values) {
            if (auto* renderable = dynamic_cast<IRenderable*>(entity.get())) {
                renderable->Render(ctx);
            }
        }
    }

    void World::Initialize() {
        m_directionalLight.Initialize();
        for (auto& entity: m_entities | std::views::values) {
            for (auto& component : entity.get()->GetComponents()) {
                component->Initialize();
            }
        }
    }

    void World::Update(double deltaTime) {
        { m_elapsedTime += deltaTime; }
        for (auto& entity: m_entities | std::views::values) {
            for (auto& component : entity.get()->GetComponents()) {
                component->Update(deltaTime);
            }
            if (auto* updatable = dynamic_cast<IUpdatable*>(entity.get())) {
                updatable->Update(deltaTime);
            }
        }
    }
}
