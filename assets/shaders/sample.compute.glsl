#version 460 core

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;

struct Data
{
    uint value;
};

layout(std430, binding = 0) buffer dataStore
{
    Data data[];
};

uniform uint uGridW;
uniform uint uGridH;

void main()
{
    uint x = gl_WorkGroupID.x;
    uint y = gl_WorkGroupID.y;

    if (x >= uGridW || y >= uGridH)
        return;

    uint index = x * uGridW + y;

    Data value;
    value.value = index;

    data[index] = value;
}
