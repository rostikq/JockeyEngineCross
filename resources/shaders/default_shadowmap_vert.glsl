#version 460 core

layout(location = 0) in vec3 aPosition;

uniform mat4 uProjectionMtx;
uniform mat4 uViewMtx;
uniform mat4 uModelMtx;

out vec4 uPos;

void main()
{
    gl_Position = uProjectionMtx * uViewMtx * uModelMtx * vec4(aPosition, 1.0);
    uPos = gl_Position;
}