#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 orientation;

out vec3 vertexColor;

void main()
{
    vertexColor = aColor;

    // Transform 3D coordinates to clip space
    gl_Position = projection * view * model * orientation *  vec4(aPos, 1.0);
}