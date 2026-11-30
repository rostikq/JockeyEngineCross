//
// Created by rostikq on 7/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "Model.h"

namespace JE {
    void Model::Init() {
        for (auto& [name, mesh] : m_meshes) {
            mesh->Initialize();
        }
    }

    void Model::Render(const RenderContext &context) {
        for (auto& [name, mesh]: m_meshes) {
            mesh->Render(context);
        }
    }

    std::shared_ptr<Model> Model::LoadFromFile(const std::string &fileName) {
        Assimp::Importer importer;

        const aiScene* scene = importer.ReadFile(fileName, aiProcess_Triangulate | aiProcess_GenSmoothNormals |
            aiProcess_CalcTangentSpace);

        if (!scene || !scene->mRootNode) {
            Logger::Error("Assimp error:", importer.GetErrorString());
            return nullptr;
        }

        std::shared_ptr<Model> model = std::make_shared<Model>();

        ProcessNode(scene->mRootNode, scene, *model);

        Logger::Info("Model ", fileName, " loaded with ", model->m_meshes.size(), " meshes");

        model->Init();

        return model;
    }

    void Model::ProcessNode(aiNode *node, const aiScene *scene, Model& model, Matrix4x4) {
        auto mat = node->mTransformation;
        Matrix4x4 transform = Matrix4x4(mat.a1, mat.b1, mat.c1, mat.d1,
                                        mat.a2, mat.b2, mat.c2, mat.d2,
                                        mat.a3, mat.b3, mat.c3, mat.d3,
                                        mat.a4, mat.b4, mat.c4, mat.d4);

        for (unsigned int i = 0; i < node->mNumMeshes; i++) {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            model.m_meshes[node->mName.C_Str()] = ProcessMesh(mesh, transform);
        }

        for (unsigned int i = 0; i < node->mNumChildren; i++) {
            ProcessNode(node->mChildren[i], scene, model);
        }
    }

    std::shared_ptr<Mesh> Model::ProcessMesh(aiMesh *mesh, Matrix4x4& transform) {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
            Vertex vertex;
            vertex.position.x = mesh->mVertices[i].x;
            vertex.position.y = mesh->mVertices[i].y;
            vertex.position.z = mesh->mVertices[i].z;

            vertex.position = Vector4(vertex.position, 1) * transform;

            if ((mesh->HasNormals())) {
                vertex.normal.x = mesh->mNormals[i].x;
                vertex.normal.y = mesh->mNormals[i].y;
                vertex.normal.z = mesh->mNormals[i].z;

                vertex.normal = Vector4(vertex.normal, 1) * transform;
            }

            if (mesh->HasTangentsAndBitangents()) {
                vertex.tangent.x = mesh->mTangents[i].x;
                vertex.tangent.y = mesh->mTangents[i].y;
                vertex.tangent.z = mesh->mTangents[i].z;

                vertex.tangent = Vector4(vertex.tangent, 1) * transform;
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