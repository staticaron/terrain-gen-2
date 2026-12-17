#version 460 core

layout(vertices = 4) out;

in vec3 vPos[];
in vec2 vUV[];

out vec3 tcPos[];
out vec2 tcUV[];

void main()
{
    tcPos[gl_InvocationID] = vPos[gl_InvocationID];
    tcUV[gl_InvocationID] = vUV[gl_InvocationID];

    if (gl_InvocationID == 0)
    {
        gl_TessLevelOuter[0] = 32;
        gl_TessLevelOuter[1] = 32;
        gl_TessLevelOuter[2] = 32;
        gl_TessLevelOuter[3] = 32;

        gl_TessLevelInner[0] = 16;
        gl_TessLevelInner[1] = 16;
    }
}
