#version 460 core

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;

layout(std430, binding = 0) buffer Points
{
    vec4 point[];
};

layout(std430, binding = 1) buffer Indices
{
    uint indices[];
};

layout(rgba8, binding = 0) uniform readonly image2D noiseTex;

uniform uint uGridX;
uniform uint uGridY;

uniform vec3 uTerrainSize;
uniform float uTerrainMaxHeight;

void main()
{
    uint x = gl_WorkGroupID.x;
    uint y = gl_WorkGroupID.y;

    if (x >= uGridX || y >= uGridY)
        return;

    uint cellIndex = y * uGridY + x;
    uint vertexStartLocation = cellIndex * 4;

    // clang-format off
    float terrainHeight0 = imageLoad(noiseTex, ivec2(x, y)).x;
    float terrainHeight1 = imageLoad(noiseTex, ivec2(x + 1, y)).x;
    float terrainHeight2 = imageLoad(noiseTex, ivec2(x + 1, y + 1)).x;
    float terrainHeight3 = imageLoad(noiseTex, ivec2(x, y + 1)).x;
    // clang-format on

    point[vertexStartLocation + 0] = vec4(x * uTerrainSize.x, terrainHeight0 * uTerrainSize.y * uTerrainMaxHeight, y * uTerrainSize.z, 1.0f);
    point[vertexStartLocation + 1] = vec4(x * uTerrainSize.x + uTerrainSize.x, terrainHeight1 * uTerrainSize.y * uTerrainMaxHeight, y * uTerrainSize.z, 1.0f);
    point[vertexStartLocation + 2] = vec4(x * uTerrainSize.x + uTerrainSize.x, terrainHeight2 * uTerrainSize.y * uTerrainMaxHeight, y * uTerrainSize.z + uTerrainSize.z, 1.0f);
    point[vertexStartLocation + 3] = vec4(x * uTerrainSize.x, terrainHeight3 * uTerrainSize.y * uTerrainMaxHeight, y * uTerrainSize.z + uTerrainSize.z, 1.0f);

    uint indicesStartLocation = cellIndex * 6;

    indices[indicesStartLocation + 0] = cellIndex * 4 + 0;
    indices[indicesStartLocation + 1] = cellIndex * 4 + 1;
    indices[indicesStartLocation + 2] = cellIndex * 4 + 2;
    indices[indicesStartLocation + 3] = cellIndex * 4 + 2;
    indices[indicesStartLocation + 4] = cellIndex * 4 + 3;
    indices[indicesStartLocation + 5] = cellIndex * 4 + 0;
}
