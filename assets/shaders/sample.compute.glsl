#version 460 core
layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;

layout(rgba8, binding = 0) uniform writeonly image2D image;

uniform uint uGridW;
uniform uint uGridH;

float rand(vec2 co) {
    return fract(sin(dot(co, vec2(12.9898, 78.233))) * 43758.5453);
}

void main()
{
    uint x = gl_WorkGroupID.x;
    uint y = gl_WorkGroupID.y;

    if (x >= uGridW || y >= uGridH)
        return;

    float noise = rand(vec2(x, y));

    imageStore(image, ivec2(x, y), vec4(noise, noise, noise, 1.0));
}
