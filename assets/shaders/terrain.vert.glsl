#version 460 core

layout(location = 0) in vec4 aPosition;
layout(location = 1) in vec2 aUV;

out vec3 vPos;
out vec2 vUV;

void main()
{
    vPos = aPosition.xyz;
    vUV = aUV;
}
