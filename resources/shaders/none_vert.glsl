#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUV;

uniform mat4 uProjectionMtx;
uniform mat4 uViewMtx;
uniform mat4 uModelMtx;
uniform float uTime;

out vec2 vUV;
out float vTime;

void main()
{
    vec4 worldPos = uModelMtx * vec4(aPosition, 1.0);

    vUV = aUV;
    vTime = uTime;
    gl_Position = uProjectionMtx * uViewMtx * worldPos;
}