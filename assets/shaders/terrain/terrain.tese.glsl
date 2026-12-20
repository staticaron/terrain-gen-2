#version 460 core

layout(quads, fractional_odd_spacing, ccw) in;

layout(std140, binding = 0) uniform TransformUniformBuffer
{
    mat4 viewMtx;
    mat4 projMtx;

    vec3 cameraPosition;
};

layout(std140, binding = 2) uniform TerrainUniformBuffer
{
    uvec2 patchCount;
    vec3 size;

    float terrainHeightMult;

    float minTerrainTessellationLevel;
    float maxTerrainTessellationLevel;

    float minDistance;
    float maxDistance;
};

uniform mat4 uModelMtx;
uniform sampler2D uNoiseTex;

in vec3 tescPos[];
in vec2 tescUV[];

out float teseHeight;

float getNoiseAtPoint(vec2 coordinate)
{
    return textureLod(uNoiseTex, coordinate, 0.0f).x;
}

void main()
{
    vec2 uv = gl_TessCoord.xy;

    vec3 positionOnUpperEdge = mix(tescPos[0], tescPos[1], uv.x);
    vec3 positionOnLowerEdge = mix(tescPos[3], tescPos[2], uv.x);
    vec3 pointPosition = mix(positionOnUpperEdge, positionOnLowerEdge, uv.y);

    vec2 uvOnUpperEdge = mix(tescUV[0], tescUV[1], uv.x);
    vec2 uvOnLowerEdge = mix(tescUV[3], tescUV[2], uv.x);
    vec2 pointUV = mix(uvOnUpperEdge, uvOnLowerEdge, uv.y);

    teseHeight = getNoiseAtPoint(pointUV);
    pointPosition.y = teseHeight * terrainHeightMult;

    gl_Position = projMtx * viewMtx * uModelMtx * vec4(pointPosition, 1.0f);
}
