#version 460 core

in vec2 vUV;

uniform sampler2D uFontAtlas;
uniform vec4 uColor;
out vec4 FragColor;
uniform float uGlobalAlpha;

void main()
{
    FragColor = vec4( uColor.rgb, texture(uFontAtlas, vUV).r* uColor.a);
}
