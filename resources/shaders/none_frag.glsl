#version 460 core

in vec2 vUV;
in float vTime;

uniform sampler2D uTexture;
out vec4 FragColor;

void main()
{
    
    FragColor = (sin(vTime * 5) * 0.25 + 0.75) * vec4(1.0, 0.2275, 0.2275, 1.0);
}
