#version 460 core

layout(location = 0) in vec4 aPosition;
layout(location = 1) in vec2 aUV;

out vec2 UVin;

void main()
{
    gl_Position = aPosition;
    UVin = aUV;
}
