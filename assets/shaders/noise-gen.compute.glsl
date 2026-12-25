#version 460 core
layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;

layout(rgba8, binding = 0) uniform writeonly image2D imgOutput;

layout(std140, binding = 0) uniform NoiseProperties
{
    uvec2 gridSize;

    uint octaves;
    float frequency;
    float lacunarity;
    float gain;

    float maxHeight;
    float zoom;
};

uniform float uDisplacementAmount = 0.0f;

uniform vec2 uOffsetXY;

float rand(vec2 co) {
    return fract(sin(dot(co, vec2(12.9898, 78.233))) * 43758.5453);
}

vec2 hash(vec2 p) {
    p = vec2(dot(p, vec2(127.1, 311.7)), dot(p, vec2(269.5, 183.3)));
    return -1.0 + 2.0 * fract(sin(p) * 43758.5453123);
}

float perlin_noise(vec2 p) {
    vec2 i = floor(p);
    vec2 f = fract(p);

    vec2 u = f * f * f * (f * (f * 6.0 - 15.0) + 10.0);

    float ga = dot(hash(i + vec2(0.0, 0.0)), f - vec2(0.0, 0.0));
    float gb = dot(hash(i + vec2(1.0, 0.0)), f - vec2(1.0, 0.0));
    float gc = dot(hash(i + vec2(0.0, 1.0)), f - vec2(0.0, 1.0));
    float gd = dot(hash(i + vec2(1.0, 1.0)), f - vec2(1.0, 1.0));

    return mix(mix(ga, gb, u.x),
        mix(gc, gd, u.x), u.y);
}

float get_noise_at_point(ivec2 point)
{
    uint octaves = octaves;
    float frequency = frequency;

    float amplitude = 1.0;

    float x = point.x * zoom;
    float z = point.y * zoom;

    vec3 pos;
    pos.x = (x / (gridSize.x + 1)) - 0.5;
    pos.z = (z / (gridSize.y + 1)) - 0.5;

    vec2 offsetXY;
    offsetXY.x = uOffsetXY.x / float(gridSize.x + 1);
    offsetXY.y = uOffsetXY.y / float(gridSize.y + 1);

    float noise = 0.0;
    float maxValue = 0.0;

    while (octaves > 0)
    {
        float currentNoise = perlin_noise(vec2((pos.x + offsetXY.x) * frequency, (pos.z + offsetXY.y) * frequency));
        noise += currentNoise * amplitude;

        maxValue += amplitude;

        frequency *= lacunarity;
        amplitude *= gain;

        octaves = octaves - 1;
    }

    // float normalizedNoise = noise / mix(1.0, maxValue, maxValue > 0);

    if (maxValue > 0.0)
    {
        noise /= maxValue;
    }

    return noise * 0.5 + 0.5;
}

void main()
{
    uint x = gl_WorkGroupID.x;
    uint y = gl_WorkGroupID.y;

    if (x >= gridSize.x + 2 || y >= gridSize.y + 2)
        return;

    float noise = get_noise_at_point(ivec2(x, y));

    imageStore(imgOutput, ivec2(x, y), vec4(noise, noise, noise, 1.0));
}
