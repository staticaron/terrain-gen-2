#version 460 core

layout(location = 0) out vec4 color;

in float teseHeight;

void main()
{
    color = vec4(teseHeight, teseHeight, teseHeight, 1.0f);
}
