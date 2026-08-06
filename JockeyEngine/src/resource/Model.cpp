//
// Created by rostikq on 7/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "Model.h"

namespace JE {
    void Model::Init() {
        for (auto& mesh: m_meshes) {
            mesh->Initialize();
        }
    }

    void Model::Render(const RenderContext &context) {
        for (auto& mesh: m_meshes) {
            mesh->Render(context);
        }
    }

    std::shared_ptr<Model> Model::LoadFromFile(const std::string &fileName) {
        Assimp::Importer importer;

        const aiScene* scene = importer.ReadFile(fileName, aiProcess_Triangulate | aiProcess_GenSmoothNormals);

        if (!scene || !scene->mRootNode) {
            Logger::Log("Assimp error:", importer.GetErrorString());
            return nullptr;
        }

        std::shared_ptr<Model> model = std::make_shared<Model>();

        ProcessNode(scene->mRootNode, scene, *model);

        Logger::Log("Model ", fileName, " loaded with ", model->m_meshes.size(), " meshes");

        model->Init();

        return model;
    }

    void Model::ProcessNode(aiNode *node, const aiScene *scene, Model& model) {
        for (unsigned int i = 0; i < node->mNumMeshes; i++) {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            model.m_meshes.push_back(ProcessMesh(mesh));
        }

        for (unsigned int i = 0; i < node->mNumChildren; i++) {
            ProcessNode(node->mChildren[i], scene, model);
        }
    }

    std::shared_ptr<Mesh> Model::ProcessMesh(aiMesh *mesh) {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
            Vertex vertex;
            vertex.position.x = mesh->mVertices[i].x;
            vertex.position.y = mesh->mVertices[i].y;
            vertex.position.z = mesh->mVertices[i].z;

            if ((mesh->HasNormals())) {
                vertex.normal.x = mesh->mNormals[i].x;
                vertex.normal.y = mesh->mNormals[i].y;
                vertex.normal.z = mesh->mNormals[i].z;
            }

            if (mesh->HasTextureCoords(0)) {
                vertex.uv.x = mesh->mTextureCoords[0][i].x;
                vertex.uv.y = mesh->mTextureCoords[0][i].y;
            }
            else {
                vertex.uv.x = 0;
                vertex.uv.y = 0;
            }

            vertices.push_back(vertex);
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
            aiFace face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; j++) {
                indices.push_back(face.mIndices[j]);
            }
        }

        return std::make_shared<Mesh>(vertices, indices);
    }
} // JE