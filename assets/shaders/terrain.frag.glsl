#version 460 core

layout(location = 0) out vec4 color;

layout(std140, binding = 1) uniform LightingData
{
    vec4 lightColor;
    vec3 lightDirection;
    float lightIntensity;
};

in float vHeight;

void main()
{
    float h = (vHeight + 16) / 64.0;
    color = vec4(h, h, h, 1.0);
}
