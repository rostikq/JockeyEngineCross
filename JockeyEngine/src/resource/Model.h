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
        std::map<std::string, std::shared_ptr<Mesh>> m_meshes;
    public:
        Model() = default;



        void Render(const RenderContext& context);

        void Init();


        void SetTextureForAllMeshes(const std::shared_ptr<Texture>& texture, const std::string& name = "diffuse") {
            for (auto& [ meshName ,mesh]: m_meshes) {
                mesh->SetTexture(texture, name);
            }
        }

        void SetTextureForMesh(const std::shared_ptr<Texture>& texture, const std::string& name, const std::string& textureName = "diffuse") {
            if (!m_meshes.contains(name)) return;

            m_meshes[name]->SetTexture(texture, textureName);
        }

        std::map<std::string, std::shared_ptr<Mesh>>& GetMeshes() {
            return m_meshes;
        }

        static std::shared_ptr<Model> LoadFromFile(const std::string& fileName);
        static void ProcessNode(aiNode* node, const aiScene* scene, Model& model, Matrix4x4 hierarchyTransform =
            Matrix4x4(1));
        static std::shared_ptr<Mesh> ProcessMesh(aiMesh* mesh, Matrix4x4& transform);
    };
} // JE