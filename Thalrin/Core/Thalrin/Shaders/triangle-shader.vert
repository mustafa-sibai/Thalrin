#version 450

layout (location = 0) in vec3 positions;
layout (location = 1) in vec4 inColor;
layout (location = 2) in vec3 inNormal;

layout (location = 0) out vec4 outColor;
layout (location = 1) out vec3 outNormal;
layout (location = 2) out vec3 outPosition;

layout(push_constant) uniform PushConstants
{
    mat4 mvp;
    mat4 model;
} pc;

void main() {
    gl_Position = pc.mvp * vec4(positions, 1.0);
    outColor = inColor;
    outNormal = mat3(pc.model) * inNormal;
    outPosition = vec3(pc.model * vec4(positions, 1.0));
}