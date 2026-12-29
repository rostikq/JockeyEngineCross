//
// Created by rostikq on 12/16/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "ComponentStorage.h"

#include "components/GlobalLightComponent.h"
#include "components/Skybox.h"
#include "components/TransformComponent.h"
#include "components/renderable/BillboardRenderComponent.h"
#include "components/renderable/ModelRenderComponent.h"
#include "components/renderer/ProjectionCameraComponent.h"
#include "ui-components/renderable/UISpriteComponent.h"
#include "ui-components/renderable/UITextComponent.h"

namespace JE {

    template class JE_API JE::ComponentStorage<JE::TransformComponent>;
    template class JE_API JE::ComponentStorage<JE::UITransformComponent>;
    template class JE_API JE::ComponentStorage<JE::BillboardRenderComponent>;
    template class JE_API JE::ComponentStorage<JE::UITextComponent>;
    template class JE_API JE::ComponentStorage<JE::UISpriteComponent>;
    template class JE_API JE::ComponentStorage<JE::ProjectionCameraComponent>;
    template class JE_API JE::ComponentStorage<JE::ModelRenderComponent>;
    template class JE_API ComponentStorage<JE::GlobalLightComponent>;
    template class JE_API ComponentStorage<JE::PointLight>;
    template class JE_API ComponentStorage<JE::Skybox>;
} // JE