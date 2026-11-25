#version 460 core

layout(location = 0) in vec4 aPosition;
layout(location = 1) in vec4 aColor;

layout(std140, binding = 0) uniform TransformMtx {
    mat4 uView;
    mat4 uProj;
};

uniform mat4 uModel;

out vec4 vCol;

void main()
{
    gl_Position = uProj * uView * uModel * aPosition;
    vCol = aColor;
}
