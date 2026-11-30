#version 460 core

layout(location = 0) in vec2 aPosition;
layout(location = 1) in vec2 aUV;

uniform mat4 uProjectionMtx;
uniform vec2 uPosition;
uniform vec2 uBoundingBox;
uniform int uHorizontalAlignment; // -1 = left, 0 = center, 1 = right
uniform float uRotation;
uniform float uScale;

out vec2 vUV;

void main()
{
    vec4 worldPos = vec4(aPosition.xy, 0.0,1.0);
    worldPos.xy += vec2(
        uHorizontalAlignment == -1 ? 0.0 : (uHorizontalAlignment == 0 ? -uBoundingBox.x * 0.5 : -uBoundingBox.x),
        0.0
    ); // What?! 
    worldPos.xy *= uScale;
    worldPos.y *= -1.0; // Flip Y axis for text rendering
    worldPos.xy = vec2(
        worldPos.x * cos(uRotation) - worldPos.y * sin(uRotation),
        worldPos.x * sin(uRotation) + worldPos.y * cos(uRotation)
    );
    worldPos.xy += uPosition;


    gl_Position = uProjectionMtx * worldPos;
    vUV = aUV;
}