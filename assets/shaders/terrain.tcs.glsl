#version 460 core

layout(vertices = 4) out;

in vec2 UVin[];
out vec2 UVout[];

void main()
{
    gl_out[gl_InvocationID].gl_Position = gl_in[gl_InvocationID].gl_Position;
    UVout[gl_InvocationID] = UVin[gl_InvocationID];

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
