#version 460 core

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

uniform sampler2D uTexture;


out vec4 FragColor;

void main()
{
    FragColor = vec4(texture(uTexture, vUV).rgb, 1.0);
}