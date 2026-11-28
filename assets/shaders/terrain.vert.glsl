#version 460 core

layout(location = 0) in vec4 aPosition;

layout(std140, binding = 0) uniform TransformMtx {
    mat4 uView;
    mat4 uProj;
};

uniform mat4 uModel;

void main()
{
    gl_Position = uProj * uView * uModel * aPosition;
}
