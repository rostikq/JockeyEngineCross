//
// Created by rostikq on 12/3/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "WorldRenderer.h"

#include "components/GlobalLightComponent.h"
#include "components/Skybox.h"
#include "components/renderable/BillboardRenderComponent.h"
#include "components/renderable/ModelRenderComponent.h"

namespace JE {
    void WorldRenderer::RecollectImportantLights() {
        m_importantLights.clear();
        m_importantLights.reserve(m_world.GetComponentsView<PointLight>().size());
        for (auto& light : m_world.GetComponentsView<PointLight>()) {
            m_importantLights.push_back(light.GetData());
        }

        TransformComponent* transform = m_world.GetComponent<TransformComponent>(m_camera);

        std::sort(
            m_importantLights.begin(), m_importantLights.end(),
            [transform](
                const PointLight::PointLightData& a,
                const PointLight::PointLightData& b) {
                const Vector3 aPos{a.positionAndDistance.x, a.positionAndDistance.y, a.positionAndDistance.z};
                const Vector3 bPos{b.positionAndDistance.x, b.positionAndDistance.y, b.positionAndDistance.z};
                return SqrLength(aPos - transform->GetPosition()) < SqrLength(bPos - transform->GetPosition());
            });

        size_t lightCount = std::min<size_t>(m_importantLights.size(), 8);

        std::memcpy(m_renderContext.pointLightData, m_importantLights.data(), sizeof(PointLight::PointLightData) *
            lightCount);
        for (int i = 8 - lightCount; i > 0; i--) {
            m_renderContext.pointLightData[lightCount + i].positionAndDistance = Vector4(0, 0, 0, 0);
            m_renderContext.pointLightData[lightCount + i].colorAndIntensity = Vector4(0, 0, 0, 0);
        }
    }

    void WorldRenderer::Render() {
        auto m_cameraComponent = m_world.GetComponent<ProjectionCameraComponent>(m_camera);
        if (!m_cameraComponent) return;

        RecollectImportantLights();

        m_renderContext.projectionMatrix = m_cameraComponent->GetProjectionMatrix();
        m_renderContext.viewMatrix = m_cameraComponent->GetViewMatrix();
        m_renderContext.cameraUp = m_cameraComponent->GetUp();
        m_renderContext.cameraRight = m_cameraComponent->GetRight();
        m_renderContext.cameraPosition = m_world.GetComponent<TransformComponent>(m_camera)->GetPosition();

        glEnable(GL_DEPTH_TEST);
        try {
            if (!m_world.GetComponentsView<GlobalLightComponent>().empty()) {
                GlobalLightComponent& light = m_world.GetComponentsView<GlobalLightComponent>().front();
                m_renderContext.globalLightIntensity = light.GetIntensity();
                m_renderContext.globalLightDirection = light.GetDirection();
                m_renderContext.globalLightColor = light.GetColor();
                m_renderContext.ambientColor = light.GetAmbientColor();
            }

            if (!m_world.GetComponentsView<Skybox>().empty()) {
                Skybox& skybox = m_world.GetComponentsView<Skybox>().front();
                glDisable(GL_DEPTH_TEST);
                skybox.Render(m_renderContext);
                glEnable(GL_DEPTH_TEST);
            }

            if (!m_world.GetComponentsView<BillboardRenderComponent>().empty()) {
                for (RenderableComponent& component : m_world.GetComponentsView<BillboardRenderComponent>()) {
                    glDisable(GL_CULL_FACE);
                    component.Render(m_renderContext);
                    glEnable(GL_CULL_FACE);
                }
            }
            if (!m_world.GetComponentsView<ModelRenderComponent>().empty()) {
                for (RenderableComponent& component : m_world.GetComponentsView<ModelRenderComponent>()) {
                    component.Render(m_renderContext);
                }
            }
        }
        catch (std::out_of_range& exception) {

        }
    }
} // JE