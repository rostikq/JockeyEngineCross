//
// Created by rostikq on 7/24/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#ifndef JOCKEYENGINECROSS_DEFAULTTEXTURE_H
#define JOCKEYENGINECROSS_DEFAULTTEXTURE_H
#include "Texture.h"
#include "core/ResourceManager.h"

namespace JE::Default {
    inline void LoadDefaultTextures() {
        ResourceManager::GetInstance().AddResource("t_placeholder_sprite",Texture::LoadFromFile("resources/textures/placeholder_sprite.png"));
        ResourceManager::GetInstance().AddResource("t_dev",Texture::LoadFromFile("resources/textures/dev.png"));
    }
}

#endif //JOCKEYENGINECROSS_DEFAULTTEXTURE_H