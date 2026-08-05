//
// Created by rostikq on 6/8/2026.
//

#include "World.h"

#include <ranges>

#include "Camera.h"
#include "IRenderable.h"

namespace JE {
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
}
