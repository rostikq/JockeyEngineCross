//
// Created by rostikq on 8/15/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "SkinnedModel.h"

#include <array>

#include "Model.h"
#include "anim/Animation.h"
#include "assimp/Importer.hpp"
#include "assimp/postprocess.h"
#include "assimp/scene.h"

namespace JE {
    SkinnedModel::SkinnedModel() {
    }

    std::shared_ptr<SkinnedModel> SkinnedModel::LoadFromFile(const std::string &path) {
        std::printf("Trying to load skinned model from file: %s\n", path.c_str());


        Assimp::Importer importer;

        const aiScene* scene = importer.ReadFile(path.c_str(), aiProcess_Triangulate);

        std::printf("Animation count: %i\n", scene->mNumAnimations);

        auto model = std::make_shared<SkinnedModel>();

        ProcessNode(scene->mRootNode, scene, *model);

        if (scene->HasAnimations())
            for (int i = 0; i < scene->mNumAnimations; i++ ) {
                printf("%i anim: %s\n", i, scene->mAnimations[i]->mName.C_Str());
                Animation animation(scene, scene->mAnimations[i]->mName.C_Str(), &(*model));
                model->m_animations[ std::string(scene->mAnimations[i]->mName.C_Str())] = animation;
            }

        return model;
    }

    std::shared_ptr<SkinnedMesh> SkinnedModel::ProcessMesh(const aiMesh* mesh, SkinnedModel& model) {
        std::vector<SkinnedVertex> vertices;
        std::vector<unsigned int> indices;

        for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
            SkinnedVertex vertex{};
            vertex.Position = Vector3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);
            vertex.Normal = Vector3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
            if (mesh->HasTextureCoords(0)) {
                vertex.TexCoord = Vector2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
            }
            else {
                vertex.TexCoord = Vector2(0.0f, 0.0f);
            }
            vertices.push_back(vertex);
        }
        for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
            indices.push_back(mesh->mFaces[i].mIndices[0]);
            indices.push_back(mesh->mFaces[i].mIndices[1]);
            indices.push_back(mesh->mFaces[i].mIndices[2]);
        }

        for (unsigned int i = 0; i < mesh->mNumBones; i++) {
            int id = -1;
            std::string boneName = mesh->mBones[i]->mName.C_Str();
            if (model.m_boneMap.find(boneName) == model.m_boneMap.end()) {
                BoneInfo boneInfo;
                boneInfo.BoneIndex = model.m_boneCount;
                auto& mtx = mesh->mBones[i]->mOffsetMatrix;
                boneInfo.OffsetMatrix = Matrix4x4(
                    mtx.a1, mtx.b1, mtx.c1, mtx.d1,
                    mtx.a2, mtx.b2, mtx.c2, mtx.d2,
                    mtx.a3, mtx.b3, mtx.c3, mtx.d3,
                    mtx.a4, mtx.b4, mtx.c4, mtx.d4);
                model.m_boneMap[boneName] = boneInfo;
                id = model.m_boneCount;
                model.m_boneCount++;
            }
            else {
                id = model.m_boneMap[boneName].BoneIndex;
            }
            assert(id != -1);
            auto weights = mesh->mBones[i]->mWeights;
            int numWeights = mesh->mBones[i]->mNumWeights;
            for (unsigned int weightIndex = 0; weightIndex < numWeights; weightIndex++) {
                int vertexId = weights[weightIndex].mVertexId;
                float weight = weights[weightIndex].mWeight;
                assert(vertexId < vertices.size());
                for (unsigned int vertexWeightId = 0; vertexWeightId < 4; vertexWeightId++) {
                    if (vertices[vertexId].BoneIndex[vertexWeightId] < 0) {
                        vertices[vertexId].BoneIndex[vertexWeightId] = id;
                        vertices[vertexId].BoneWeight[vertexWeightId] = weight;
                        break;
                    }
                }
            }
        }

        return std::make_shared<SkinnedMesh>(vertices, indices);
    }

    void SkinnedModel::ProcessNode(const aiNode *node, const aiScene* scene, SkinnedModel &model) {
        if (node->mNumMeshes) {
            for (unsigned int i = 0; i < node->mNumMeshes; i++) {
                model.m_meshes[node->mName.C_Str()] = ProcessMesh(scene->mMeshes[node->mMeshes[i]], model);
            }
            std::printf("Mesh count: %i\n", node->mNumMeshes);
        }
        if (node->mNumChildren) {
            for (unsigned int i = 0; i < node->mNumChildren; i++) {
                ProcessNode(node->mChildren[i], scene, model);
            }
        }
    }

    Animation* SkinnedModel::GetAnimation(const std::string& name) {
        return (m_animations.contains(name)) ? &m_animations[name] : nullptr;
    }

    void SkinnedModel::Render(RenderContext &ctx, std::array<Matrix4x4, 100> finalBonesMatrices) {
        for (auto& [name, mesh]: m_meshes) {
            mesh->Render(ctx, finalBonesMatrices);
        }
    }
} // JE