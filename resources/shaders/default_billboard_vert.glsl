#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec2 aUv;
layout(location = 2) in vec3 aNormal;

uniform mat4 uProjectionMtx;
uniform mat4 uViewMtx;
uniform vec3 uCenterPosition;
uniform vec3 uCameraRight;
uniform vec3 uCameraUp;

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vUV;

void main()
{
    vec4 worldPos = vec4(uCenterPosition, 1.0) + vec4(aPosition.x * uCameraRight + aPosition.y * uCameraUp, 0.0);

    vWorldPos = worldPos.xyz;
    vNormal = aNormal;
    vUV = aUv;

    gl_Position = vec4(uProjectionMtx * uViewMtx * worldPos);
}