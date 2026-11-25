#version 460 core

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;

layout(std430, binding = 0) buffer Points
{
    vec4 point[];
};

layout(rgba8, binding = 0) uniform readonly image2D noiseTex;

uniform uint uGridX;
uniform uint uGridY;

void main()
{
    uint x = gl_WorkGroupID.x;
    uint y = gl_WorkGroupID.y;

    if (x >= uGridX || y >= uGridY)
        return;

    float uvXTerrain = x / float(uGridX);
    float uvYTerrain = y / float(uGridY);

    ivec2 noiseSize = imageSize(noiseTex);

    int uvXNoise = int(noiseSize.x * uvXTerrain);
    int uvYNoise = int(noiseSize.y * uvYTerrain);

    float noiseValue = imageLoad(noiseTex, ivec2(uvXNoise, uvYNoise)).x;

    uint index = x * uGridX + y;

    point[index] = vec4(0.0, noiseValue, 0.0, 0.0);
}
