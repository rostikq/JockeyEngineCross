#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUV;

uniform mat4 uProjectionMtx;
uniform mat4 uViewMtx;
uniform mat4 uModelMtx;

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vUV;

void main()
{
    vec4 worldPos = uModelMtx * vec4(aPosition, 1.0);

    vWorldPos = worldPos.xyz;
    vNormal = aNormal;
    vUV = aUV;

    gl_Position = uProjectionMtx * uViewMtx * worldPos;
}