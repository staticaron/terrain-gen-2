#version 460 core

layout(quads, fractional_odd_spacing, ccw) in;

layout(std140, binding = 0) uniform TransformBuffer
{
    mat4 viewMtx;
    mat4 projMtx;
    vec3 camearPos;
};

layout(std140, binding = 2) uniform TerrainBuffer
{
    float terrainHeightMult;
    float terrainTessellationLevel;
};

uniform mat4 uModelMtx;
uniform sampler2D uNoiseTex;

in vec3 tcPos[];
in vec2 tcUV[];

out float vHeight;

void main()
{
    vec2 uv = gl_TessCoord.xy;

    vec3 pointOnUpperLine = mix(tcPos[0], tcPos[1], uv.x);
    vec3 pointOnLowerLine = mix(tcPos[3], tcPos[2], uv.x);
    vec3 generatedPointLocation = mix(pointOnUpperLine, pointOnLowerLine, uv.y);

    vec2 uvOnUpperLine = mix(tcUV[0], tcUV[1], uv.x);
    vec2 uvOnLowerLine = mix(tcUV[3], tcUV[2], uv.x);
    vec2 generatedPointUV = mix(uvOnUpperLine, uvOnLowerLine, uv.y);

    vHeight = textureLod(uNoiseTex, generatedPointUV, 0.0).x;
    generatedPointLocation.y = vHeight * terrainHeightMult;

    gl_Position = projMtx * viewMtx * uModelMtx * vec4(generatedPointLocation, 1.0f);
}
