#version 460 core

layout(location = 0) out vec4 color;

layout(std140, binding = 1) uniform LightingData
{
    vec4 lightColor;
    vec3 lightDirection;
    float lightIntensity;
};

void main()
{
    color = vec4(1.0);
}
