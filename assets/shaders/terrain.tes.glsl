#version 460 core

layout(quads, fractional_odd_spacing, ccw) in;

layout(std140, binding = 0) uniform TransformMtx {
    mat4 uViewMtx;
    mat4 uProjMtx;
};

uniform mat4 uModelMtx;
uniform sampler2D uNoiseMap;

in vec2 UVout;

out float vHeight;

void main()
{
    float u = gl_TessCoord.x;
    float v = gl_TessCoord.y;

    vec2 t00 = UVout[0];
    vec2 t01 = UVout[1];
    vec2 t10 = UVout[2];
    vec2 t11 = UVout[3];

    vec2 t0 = (t01 - t00) * u + t00;
    vec2 t1 = (t11 - t10) * u + t10;
    vec2 texCoord = (t1 - t0) * v + t0;

    vHeight = texture(uNoiseMap, texCoord).y * 64 - 16.0;

    vec4 p00 = gl_in[0].gl_Position;
    vec4 p01 = gl_in[1].gl_Position;
    vec4 p10 = gl_in[2].gl_Position;
    vec4 p11 = gl_in[3].gl_Position;

    vec4 uVec = p01 - p00;
    vec4 vVec = p10 - p10;
    vec4 normal = normalize(vec4(cross(vVec.xyz, uVec.xyz), 0));

    vec4 p0 = (p01 - p00) * u + p00;
    vec4 p1 = (p11 - p10) * v + p10;
    vec4 p = (p1 - p0) * v + p0;

    p += normal * vHeight;

    gl_Position = uProjMtx * uViewMtx * uModelMtx * p;
}
