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

uniform uint terrainSize = 100;

void main()
{
    uint x = gl_WorkGroupID.x;
    uint y = gl_WorkGroupID.y;

    if (x >= uGridX || y >= uGridY)
        return;

    uint cellIndex = y * uGridY + x;
    uint vertexStartLocation = cellIndex * 4;

    ivec2 noiseSize = imageSize(noiseTex);

    float terrainHeight0 = imageLoad(noiseTex, ivec2(x, y)).x;
    float terrainHeight1 = imageLoad(noiseTex, ivec2(x + 1, y)).x;
    float terrainHeight2 = imageLoad(noiseTex, ivec2(x + 1, y + 1)).x;
    float terrainHeight3 = imageLoad(noiseTex, ivec2(x, y + 1)).x;

    point[vertexStartLocation + 0] = vec4(x * terrainSize, terrainHeight0 * terrainSize * 5, y * terrainSize, 1.0f);
    point[vertexStartLocation + 1] = vec4(x * terrainSize + terrainSize, terrainHeight1 * terrainSize * 5, y * terrainSize, 1.0f);
    point[vertexStartLocation + 2] = vec4(x * terrainSize + terrainSize, terrainHeight2 * terrainSize * 5, y * terrainSize + terrainSize, 1.0f);
    point[vertexStartLocation + 3] = vec4(x * terrainSize, terrainHeight3 * terrainSize * 5, y * terrainSize + terrainSize, 1.0f);

    uint indicesStartLocation = cellIndex * 6;

    indices[indicesStartLocation + 0] = cellIndex * 4 + 0;
    indices[indicesStartLocation + 1] = cellIndex * 4 + 1;
    indices[indicesStartLocation + 2] = cellIndex * 4 + 2;
    indices[indicesStartLocation + 3] = cellIndex * 4 + 2;
    indices[indicesStartLocation + 4] = cellIndex * 4 + 3;
    indices[indicesStartLocation + 5] = cellIndex * 4 + 0;
}
