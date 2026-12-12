#version 460 core

layout(location = 0) in vec4 aPosition;
layout(location = 1) in vec4 aColor;

layout(std140, binding = 0) uniform TransformMtx {
    mat4 uViewMtx;
    mat4 uProjMtx;
};

uniform mat4 uModelMtx;

out vec4 vColor;

void main()
{
    gl_Position = uProjMtx * uViewMtx * uModelMtx * aPosition;
    vColor = aColor;
}
