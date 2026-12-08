#version 420 core

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;
layout (location = 2) in vec4 inTangent;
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
out mat3 vTBN;

void main() {
	vec4 worldPos = uModel * vec4(inPosition, 1.0);
    vFragPos      = worldPos.xyz;
    vTexCoord     = inTexCoord;

    // Normal matrix handles non-uniform object scaling properly
    mat3 normalMatrix = transpose(inverse(mat3(uModel)));
    vec3 N = normalize(normalMatrix * inNormal);
    vec3 T = normalize(normalMatrix * inTangent.xyz);
    // Re-orthogonalize T with respect to N (Gram-Schmidt)
    T = normalize(T - dot(T, N) * N);
    vec3 B = cross(N, T) * inTangent.w;

    vTBN = mat3(T, B, N);

    gl_Position = uProj * uView * worldPos;
}
