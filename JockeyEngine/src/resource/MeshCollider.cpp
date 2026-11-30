//
// Created by rostikq on 8/27/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "MeshCollider.h"

#include <Jolt/Geometry/IndexedTriangle.h>
#include <Jolt/Physics/Collision/Shape/MeshShape.h>

namespace JE {
    MeshCollider::MeshCollider(std::shared_ptr<Model> model) {
        JPH::VertexList vertices;
        JPH::IndexedTriangleList indices;

        int previousIndexSum = 0;
        for (auto& [name ,mesh] : model->GetMeshes()) {
            for (auto& vertex : mesh->GetVertices()) {
                vertices.emplace_back(vertex.position.x, vertex.position.y, vertex.position.z);
            }
            for (int indexId = 0; indexId < mesh->GetIndices().size(); indexId += 3) {
                JPH::IndexedTriangle triangle;
                triangle.mIdx[0] = previousIndexSum + mesh->GetIndices()[indexId];
                triangle.mIdx[1] = previousIndexSum + mesh->GetIndices()[indexId + 1];
                triangle.mIdx[2] = previousIndexSum + mesh->GetIndices()[indexId + 2];
                indices.push_back(triangle);
            }
            previousIndexSum += mesh->GetVertices().size();
        }
        JPH::MeshShapeSettings shapeSettings(vertices, indices);

        JPH::ShapeSettings::ShapeResult result = shapeSettings.Create();
        if (result.IsValid()) {
            m_shapeRef = result.Get();
        } else {
            m_shapeRef = nullptr;
        }
    }
} // JE