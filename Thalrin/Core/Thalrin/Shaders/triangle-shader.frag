#version 450

layout(location = 0) in vec4 inColor;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec3 inPosition;

layout(location = 0) out vec4 outColor;

const vec3 cameraPosition = vec3(0.0, 0.0, -5.0);
const vec3 directionToLight = normalize(vec3(-0.5, 1.0, -1.0));

void main() {
    vec3 normal = normalize(inNormal);
    vec3 directionToCamera = normalize(cameraPosition - inPosition);
    vec3 reflection = reflect(-directionToLight, normal);

    float ambient = 0.1;
    float diffuse = max(dot(normal, directionToLight), 0.0);
    float specular = diffuse > 0.0 ? 0.5 * pow(max(dot(reflection, directionToCamera), 0.0), 32.0) : 0.0;

    outColor = vec4(inColor.rgb * (ambient + diffuse) + specular, inColor.a);
}