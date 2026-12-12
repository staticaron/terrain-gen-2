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

uniform uint uGridX;
uniform uint uGridY;

uniform vec3 uTerrainSize;

void main()
{
    uint x = gl_WorkGroupID.x;
    uint y = gl_WorkGroupID.y;

    if (x >= uGridX || y >= uGridY)
        return;

    uint cellIndex = y * uGridY + x;
    uint vertexStartLocation = cellIndex * 4;

    float startingX = -(uGridX * 0.5) * uTerrainSize.x;
    float startingY = -(uGridY * 0.5) * uTerrainSize.y;

    float uvIncrementX = 1 / float(uGridX);
    float uvIncrementY = 1 / float(uGridY);

    Patch p0, p1, p2, p3;

    p0.position = vec4(startingX + (x + 0) * uTerrainSize.x, 0.0, startingY + (y + 0) * uTerrainSize.y, 0.0);
    p1.position = vec4(startingX + (x + 1) * uTerrainSize.x, 0.0, startingY + (y + 0) * uTerrainSize.y, 0.0);
    p2.position = vec4(startingX + (x + 1) * uTerrainSize.x, 0.0, startingY + (y + 1) * uTerrainSize.y, 0.0);
    p3.position = vec4(startingX + (x + 0) * uTerrainSize.x, 0.0, startingY + (y + 1) * uTerrainSize.y, 0.0);

    p0.uv = vec4((x + 0) * uvIncrementX, (0.0 + y) * uvIncrementY, 0.0, 0.0);
    p1.uv = vec4((x + 1) * uvIncrementX, (0.0 + y) * uvIncrementY, 0.0, 0.0);
    p2.uv = vec4((x + 1) * uvIncrementX, (1.0 + y) * uvIncrementY, 0.0, 0.0);
    p3.uv = vec4((x + 0) * uvIncrementX, (1.0 + y) * uvIncrementY, 0.0, 0.0);

    patchArr[vertexStartLocation + 0] = p0;
    patchArr[vertexStartLocation + 1] = p1;
    patchArr[vertexStartLocation + 2] = p2;
    patchArr[vertexStartLocation + 3] = p3;
}
