#version 460 core

layout(vertices = 4) out;

layout(std140, binding = 0) uniform TransformUniformBuffer
{
    mat4 viewMtx;
    mat4 projMtx;

    vec3 cameraPosition;
};

layout(std140, binding = 1) uniform PlayerUniformBuffer
{
    vec3 playerPosition;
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

in vec3 vPos[];
in vec2 vUV[];

out vec3 tescPos[];
out vec2 tescUV[];

float getTessellationLevel(vec3 p1, vec3 p2)
{
    vec3 midPoint = (p1 + p2) * 0.5f;
    vec3 midPointWorldPos = (uModelMtx * vec4(midPoint, 1.0f)).xyz;

    float distanceFromCamera = distance(midPointWorldPos, playerPosition);
    float distanceFromCameraClamped = clamp(distanceFromCamera, minDistance, maxDistance);

    float t = (distanceFromCameraClamped - minDistance) / float(maxDistance - minDistance);

    float tessellationLevel = mix(maxTerrainTessellationLevel, minTerrainTessellationLevel, t);
    return tessellationLevel;
}

void main()
{
    tescPos[gl_InvocationID] = vPos[gl_InvocationID];
    tescUV[gl_InvocationID] = vUV[gl_InvocationID];

    if (gl_InvocationID == 0)
    {
        gl_TessLevelOuter[0] = getTessellationLevel(tescPos[0], tescPos[3]);
        gl_TessLevelOuter[1] = getTessellationLevel(tescPos[0], tescPos[1]);
        gl_TessLevelOuter[2] = getTessellationLevel(tescPos[1], tescPos[2]);
        gl_TessLevelOuter[3] = getTessellationLevel(tescPos[3], tescPos[2]);

        gl_TessLevelInner[0] = max(gl_TessLevelOuter[1], gl_TessLevelOuter[3]);
        gl_TessLevelInner[1] = max(gl_TessLevelOuter[0], gl_TessLevelOuter[2]);
    }
}
