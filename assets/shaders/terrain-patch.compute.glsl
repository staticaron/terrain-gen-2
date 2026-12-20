#version 460 core

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;

struct Patch
{
    vec4 position;
    vec4 uv;
};

layout(std430, binding = 0) buffer Points
{
    Patch patchArr[];
};

layout(std140, binding = 0) uniform TerrainProperties
{
    uvec2 patchCount;
    vec3 size;

    float terrainHeightMult;

    float minTessellationLevel;
    float maxTessellationLeve;

    float minCameraDistance;
    float maxCameraDistance;
};

void main()
{
    uint x = gl_WorkGroupID.x;
    uint y = gl_WorkGroupID.y;

    if (x >= patchCount.x || y >= patchCount.y)
        return;

    uint cellIndex = y * patchCount.y + x;
    uint vertexStartLocation = cellIndex * 4;

    float startingX = -(patchCount.x * 0.5) * size.x;
    float startingY = -(patchCount.y * 0.5) * size.y;

    float uvIncrementX = 1 / float(patchCount.x);
    float uvIncrementY = 1 / float(patchCount.y);

    Patch p0, p1, p2, p3;

    p0.position = vec4(startingX + (x + 0) * size.x, 0.0, startingY + (y + 0) * size.y, 0.0);
    p1.position = vec4(startingX + (x + 1) * size.x, 0.0, startingY + (y + 0) * size.y, 0.0);
    p2.position = vec4(startingX + (x + 1) * size.x, 0.0, startingY + (y + 1) * size.y, 0.0);
    p3.position = vec4(startingX + (x + 0) * size.x, 0.0, startingY + (y + 1) * size.y, 0.0);

    p0.uv = vec4((x + 0) * uvIncrementX, (0.0 + y) * uvIncrementY, 0.0, 0.0);
    p1.uv = vec4((x + 1) * uvIncrementX, (0.0 + y) * uvIncrementY, 0.0, 0.0);
    p2.uv = vec4((x + 1) * uvIncrementX, (1.0 + y) * uvIncrementY, 0.0, 0.0);
    p3.uv = vec4((x + 0) * uvIncrementX, (1.0 + y) * uvIncrementY, 0.0, 0.0);

    patchArr[vertexStartLocation + 0] = p0;
    patchArr[vertexStartLocation + 1] = p1;
    patchArr[vertexStartLocation + 2] = p2;
    patchArr[vertexStartLocation + 3] = p3;
}
