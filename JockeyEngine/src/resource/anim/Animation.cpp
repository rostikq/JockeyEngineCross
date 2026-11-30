//
// Created by rostikq on 8/17/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "Animation.h"
#include "../SkinnedModel.h"

namespace JE {
    Animation::Animation(const aiScene *scene, const std::string &name, SkinnedModel *model) {
        aiAnimation* animation = scene->mAnimations[0];
        for (int i = 0; i < scene->mNumAnimations; i++) {
            if (animation->mName.C_Str() == name) {
                animation = scene->mAnimations[i];
                break;
            }
        }
        m_Duration = animation->mDuration;
        m_TicksPerSecond = animation->mTicksPerSecond;
        ReadHeirarchyData(m_RootNode, scene->mRootNode);
        ReadMissingBones(animation, *model);
    }

    void Animation::ReadMissingBones(const aiAnimation *animation, SkinnedModel &model) {
        int size = animation->mNumChannels;

        auto& boneInfoMap = model.GetBoneMap();
        uint32_t& boneCount = model.GetBoneCount();

        for (int i = 0; i < size; i++)
        {
            auto channel = animation->mChannels[i];
            std::string boneName = channel->mNodeName.data;

            if (boneInfoMap.find(boneName) == boneInfoMap.end())
            {
                boneInfoMap[boneName].BoneIndex = boneCount;
                boneCount++;
            }
            m_Bones.push_back(Bone(channel->mNodeName.data,
                boneInfoMap[channel->mNodeName.data].BoneIndex, channel));
        }

        m_BoneInfoMap = boneInfoMap;
    }

    void Animation::ReadHeirarchyData(AssimpNodeData &dest, const aiNode *src) {
        assert(src);

        dest.name = src->mName.data;
        dest.transformation = Matrix4x4(
            src->mTransformation.a1, src->mTransformation.b1, src->mTransformation.c1, src->mTransformation.d1,
            src->mTransformation.a2, src->mTransformation.b2, src->mTransformation.c2, src->mTransformation.d2,
            src->mTransformation.a3, src->mTransformation.b3, src->mTransformation.c3, src->mTransformation.d3,
            src->mTransformation.a4, src->mTransformation.b4, src->mTransformation.c4, src->mTransformation.d4);
        dest.childrenCount = src->mNumChildren;

        for (int i = 0; i < src->mNumChildren; i++)
        {
            AssimpNodeData newData;
            ReadHeirarchyData(newData, src->mChildren[i]);
            dest.children.push_back(newData);
        }
    }
} // JE