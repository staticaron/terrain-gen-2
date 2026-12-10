#version 460 core

layout(location = 0) in vec4 aPosition;

layout(std140, binding = 0) uniform TransformMtx {
    mat4 uViewMtx;
    mat4 uProjMtx;
};

uniform mat4 uModelMtx;

void main()
{
    gl_Position = uProjMtx * uViewMtx * uModelMtx * aPosition;
}
