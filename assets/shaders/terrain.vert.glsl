#version 460 core

layout(std140, binding = 0) uniform TransformMtx {
    mat4 uView;
    mat4 uProj;
};

layout(std430, binding = 0) readonly buffer Points {
    vec4 point[];
};

uniform mat4 uModel;

void main()
{
    vec4 pt = point[gl_VertexID];
    gl_Position = vec4(aPosition);
}
