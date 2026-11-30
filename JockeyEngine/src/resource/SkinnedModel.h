//
// Created by rostikq on 8/15/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <vector>

#include "SkinnedMesh.h"
#include <JEngineDLL.h>
#include <map>

#include "anim/Animation.h"
#include "anim/Bone.h"
#include "assimp/scene.h"
#include "core/BoneInfo.h"
#include "core/RenderContext.h"

namespace JE {

    class JE_API SkinnedModel : public IResource {
    private:
        std::map<std::string ,BoneInfo> m_boneMap;
        uint32_t m_boneCount = 0;

            std::map<std::string, std::shared_ptr<SkinnedMesh>> m_meshes;
        std::map<std::string, Animation> m_animations;

    public:
        SkinnedModel();

        std::map<std::string, BoneInfo>& GetBoneMap() { return m_boneMap; }
        uint32_t& GetBoneCount() { return m_boneCount; }

        Animation* GetAnimation(const std::string& name);

        void SetTextureForAllMeshes(std::shared_ptr<Texture> texture) {
            for (auto& [name, mesh]: m_meshes) {
                mesh->SetTextureForAllMeshes(texture);
            }
        }


        static std::shared_ptr<SkinnedModel> LoadFromFile(const std::string& path);
        static void ProcessNode(const aiNode* node, const aiScene* scene, SkinnedModel& model);
        static std::shared_ptr<SkinnedMesh> ProcessMesh(const aiMesh* mesh, SkinnedModel& model);

        void Render(RenderContext& ctx, std::array<Matrix4x4, 100> finalBonesMatrices);

    };
} // JE