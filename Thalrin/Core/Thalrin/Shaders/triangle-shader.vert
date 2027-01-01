#version 450

layout (location = 0) in vec3 positions;
layout (location = 1) in vec3 inColor;

layout (location = 0) out vec3 outColor;

layout(push_constant) uniform PushConstants
{
    mat4 mvp;
} pc;

void main() {
    gl_Position = pc.mvp * vec4(positions, 1.0);
    outColor = inColor;
}