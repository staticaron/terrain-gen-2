#version 460 core

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;

struct Point
{
    vec4 position;
    vec4 color;
};

layout(std430, binding = 0) buffer Points
{
    Point pointArr[];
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

    ivec2 noiseImageSize = imageSize(noiseTex);

    float pixelIncrementX = noiseImageSize.x / float(uGridX + 1);
    float pixelIncrementY = noiseImageSize.y / float(uGridY + 1);

    int pixelToSampleX = int(x * pixelIncrementX);
    int pixelToSampleXNext = int((x + 1) * pixelIncrementX);
    int pixelToSampleY = int(y * pixelIncrementY);
    int pixelToSampleYNext = int((y + 1) * pixelIncrementY);

    // clang-format off
    float terrainHeight0 = imageLoad(noiseTex, ivec2(pixelToSampleX, pixelToSampleY)).x;
    float terrainHeight1 = imageLoad(noiseTex, ivec2(pixelToSampleXNext, pixelToSampleY)).x;
    float terrainHeight2 = imageLoad(noiseTex, ivec2(pixelToSampleXNext, pixelToSampleYNext)).x;
    float terrainHeight3 = imageLoad(noiseTex, ivec2(pixelToSampleX, pixelToSampleYNext)).x;
    // clang-format on

    pointArr[vertexStartLocation + 0] = Point(vec4(x * uTerrainSize.x, terrainHeight0 * uTerrainSize.y * uTerrainMaxHeight, y * uTerrainSize.z, 1.0f), vec4(vec3(terrainHeight0), 1.0));
    pointArr[vertexStartLocation + 1] = Point(vec4(x * uTerrainSize.x + uTerrainSize.x, terrainHeight1 * uTerrainSize.y * uTerrainMaxHeight, y * uTerrainSize.z, 1.0f), vec4(vec3(terrainHeight1), 1.0));
    pointArr[vertexStartLocation + 2] = Point(vec4(x * uTerrainSize.x + uTerrainSize.x, terrainHeight2 * uTerrainSize.y * uTerrainMaxHeight, y * uTerrainSize.z + uTerrainSize.z, 1.0f), vec4(vec3(terrainHeight2), 1.0));
    pointArr[vertexStartLocation + 3] = Point(vec4(x * uTerrainSize.x, terrainHeight3 * uTerrainSize.y * uTerrainMaxHeight, y * uTerrainSize.z + uTerrainSize.z, 1.0f), vec4(vec3(terrainHeight3), 1.0));

    uint indicesStartLocation = cellIndex * 6;

    indices[indicesStartLocation + 0] = cellIndex * 4 + 0;
    indices[indicesStartLocation + 1] = cellIndex * 4 + 1;
    indices[indicesStartLocation + 2] = cellIndex * 4 + 2;
    indices[indicesStartLocation + 3] = cellIndex * 4 + 2;
    indices[indicesStartLocation + 4] = cellIndex * 4 + 3;
    indices[indicesStartLocation + 5] = cellIndex * 4 + 0;
}
