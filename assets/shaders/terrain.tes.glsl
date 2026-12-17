#version 460 core

layout(quads, fractional_odd_spacing, ccw) in;

layout(std140, binding = 0) uniform TransformMtx {
    mat4 uViewMtx;
    mat4 uProjMtx;
    float uTerrainHeightMultiplier;
};

uniform mat4 uModelMtx;
uniform sampler2D uNoiseMap;

in vec3 tcPos[];
in vec2 tcUV[];

out float vHeight;

vec3 interp3(vec3 a, vec3 b, vec3 c, vec3 d, vec2 t)
{
    vec3 bottom = mix(a, b, t.x);
    vec3 top = mix(d, c, t.x);
    return mix(bottom, top, t.y);
}

vec2 interp2(vec2 a, vec2 b, vec2 c, vec2 d, vec2 t)
{
    vec2 bottom = mix(a, b, t.x);
    vec2 top = mix(d, c, t.x);
    return mix(bottom, top, t.y);
}

float heightAt(vec2 uv)
{
    return texture(uNoiseMap, uv).x;
}

void main()
{
    vec2 t = gl_TessCoord.xy;

    vec3 pos = interp3(tcPos[0], tcPos[1], tcPos[2], tcPos[3], t);
    vec2 uv = interp2(tcUV[0], tcUV[1], tcUV[2], tcUV[3], t);

    vHeight = heightAt(uv);
    pos.y = vHeight * uTerrainHeightMultiplier;

    gl_Position = uProjMtx * uViewMtx * uModelMtx * vec4(pos, 1.0);
}
