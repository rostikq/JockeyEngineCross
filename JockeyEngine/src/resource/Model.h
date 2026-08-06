//
// Created by rostikq on 7/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "Mesh.h"
#include "core/ResourceManager.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <JEngineDLL.h>

namespace JE {
    class JE_API Model : public IResource {
    private:
        std::vector<std::shared_ptr<Mesh>> m_meshes;
    public:
        Model() = default;



        void Render(const RenderContext& context);

        void Init();


        void SetTextureForAllMeshes(const std::shared_ptr<Texture>& texture) const {
            for (auto& mesh: m_meshes) {
                mesh->SetTexture(texture);
            }
        }

        void SetTextureForMesh(const std::shared_ptr<Texture>& texture, unsigned int index) const {
            if (m_meshes.size() - 1 <= index) return;

            m_meshes[index]->SetTexture(texture);
        }

        static std::shared_ptr<Model> LoadFromFile(const std::string& fileName);
        static void ProcessNode(aiNode* node, const aiScene* scene, Model& model);
        static std::shared_ptr<Mesh> ProcessMesh(aiMesh* mesh);
    };
} // JE