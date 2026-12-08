#version 420 core

layout (location = 0) in vec3 inPosition;
layout (location = 3) in vec2 inTexCoord;

layout(std140, binding = 0) uniform FrameData {
    mat4 uView;
    mat4 uProj;
    vec3 uViewPos;
    float uTime;
};

uniform mat4 uModel;

out vec3 vFragPos;
out vec2 vTexCoord;

void main() {
    vec4 worldPos = uModel * vec4(inPosition, 1.0);
    vFragPos      = worldPos.xyz;
    vTexCoord     = inTexCoord;

	gl_Position = uProj * uView * worldPos;
}