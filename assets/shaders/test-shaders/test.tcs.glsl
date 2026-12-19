#version 460 core

layout(vertices = 4) out;

layout(std140, binding = 0) uniform TransformBuffer
{
    mat4 viewMtx;
    mat4 projMtx;
    vec3 camearPos;
};

layout(std140, binding = 2) uniform TerrainBuffer
{
    float terrainHeightMult;
    float terrainTessellationLevel;
};

uniform mat4 uModelMtx;

in vec3 vPos[];
in vec2 vUV[];

out vec3 tcPos[];
out vec2 tcUV[];

float getLevelForEdge(vec3 p1, vec3 p2)
{
    vec3 p1World = (uModelMtx * vec4(p1, 1.0f)).xyz;
    vec3 p2World = (uModelMtx * vec4(p2, 1.0f)).xyz;
    vec3 midPoint = (p1World + p2World) * 0.5f;

    float distanceFromCamera = distance(midPoint, camearPos);
    float distanceFromCameraClamped = clamp(distanceFromCamera, 10.0f, 100.0f);
    float t = (distanceFromCameraClamped - 10.0f) / (100.0f - 10.0f);

    float tessellationLevel = mix(terrainTessellationLevel, 3, t);

    return tessellationLevel;
}

void main()
{
    tcPos[gl_InvocationID] = vPos[gl_InvocationID];
    tcUV[gl_InvocationID] = vUV[gl_InvocationID];

    if (gl_InvocationID == 0)
    {
        gl_TessLevelOuter[0] = getLevelForEdge(vPos[0], vPos[3]);
        gl_TessLevelOuter[1] = getLevelForEdge(vPos[0], vPos[1]);
        gl_TessLevelOuter[2] = getLevelForEdge(vPos[1], vPos[2]);
        gl_TessLevelOuter[3] = getLevelForEdge(vPos[3], vPos[2]);

        gl_TessLevelInner[0] = max(gl_TessLevelOuter[1], gl_TessLevelOuter[3]);
        gl_TessLevelInner[1] = max(gl_TessLevelOuter[0], gl_TessLevelOuter[2]);
    }
}
