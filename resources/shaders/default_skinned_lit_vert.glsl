#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUV;
layout(location = 3) in vec4 aBoneWeights;
layout(location = 4) in ivec4 aBoneIndices;

uniform mat4 uProjectionMtx;
uniform mat4 uViewMtx;
uniform mat4 uModelMtx;
uniform mat4 uLightSpaceMtx;

const int MAX_BONES = 100;
const int MAX_BONE_INFLUENCE = 4;

uniform mat4 uFinalBonesMtxs[MAX_BONES];

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vUV;
out vec4 vLightSpacePos;

void main()
{
    vec4 totalPosition = vec4(0.0f);
    vec3 totalNormal = vec3(0.0f);

    bool hasBone = false;

    for(int i = 0 ; i < MAX_BONE_INFLUENCE ; i++)
    {
        if(aBoneIndices[i] == -1) 
            continue;
        if(aBoneIndices[i] >=MAX_BONES) 
        {
            totalPosition = vec4(aPosition,1.0f);
            break;
        }
        vec4 localPosition = uFinalBonesMtxs[aBoneIndices[i]] * vec4(aPosition,1.0f);
        totalPosition += localPosition * aBoneWeights[i];
        vec3 localNormal = mat3(uFinalBonesMtxs[aBoneIndices[i]]) * aNormal;
        totalNormal += localNormal * aBoneWeights[i];

        hasBone = true;
    }
    if (!hasBone)
{
    totalPosition = vec4(aPosition, 1.0);
    totalNormal = aNormal;
}

    vec4 worldPos = uModelMtx * totalPosition;




    vWorldPos = worldPos.xyz;
    vNormal = mat3(transpose(inverse(uModelMtx))) * totalNormal;
    vUV = aUV;
    vLightSpacePos = uLightSpaceMtx * worldPos;

    gl_Position = uProjectionMtx * uViewMtx * worldPos;
}