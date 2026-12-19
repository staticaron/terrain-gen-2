#version 460 core

layout(location = 0) out vec4 color;

in float vHeight;

void main()
{
    color = vec4(vHeight, vHeight, vHeight, 1.0f);
}
