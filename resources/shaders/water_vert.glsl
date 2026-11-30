#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUV;
layout(location = 3) in vec3 aTangent;

uniform mat4 uProjectionMtx;
uniform mat4 uViewMtx;
uniform mat4 uModelMtx;
uniform mat4 uLightSpaceMtx;
uniform float uTime;

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vUV;
out vec4 vLightSpacePos;
out mat3 vTNB;
out float vTime;

void main()
{
    vec4 worldPos = uModelMtx * vec4(aPosition, 1.0);

    vWorldPos = worldPos.xyz;
    vNormal = mat3(transpose(inverse(uModelMtx))) * aNormal;
    vUV = aUV;
    vLightSpacePos = uLightSpaceMtx * worldPos;

    vec3 N = normalize(vNormal);
    vec3 T = normalize(mat3(uModelMtx) * aTangent);
    vec3 B = normalize(cross(N, T));
    vTNB = mat3(T, B, N);

    vTime = uTime;


    gl_Position = uProjectionMtx * uViewMtx * worldPos;
}