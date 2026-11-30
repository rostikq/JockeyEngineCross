#version 460 core

layout(location = 0) in vec2 aPosition;
layout(location = 1) in vec2 aUV;

uniform mat4 uProjectionMtx;
uniform mat4 uViewMtx;

uniform vec2 uPosition;
uniform float uRotation;
uniform vec2 uSize;

out vec2 vUV;

void main()
{
    vec2 scaledPos = aPosition * uSize;
    vec2 rotatedPos = vec2(scaledPos.x * cos(uRotation) - scaledPos.y * sin(uRotation),
                            scaledPos.x * sin(uRotation) + scaledPos.y * cos(uRotation));
    vec2 worldPos = rotatedPos + uPosition;

    vUV = aUV;

    gl_Position = uProjectionMtx * uViewMtx * vec4(worldPos, 0.0, 1.0);
}