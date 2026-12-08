#version 420 core

#define MAX_POINT_LIGHTS 16
const float PI = 3.14159265359;

in vec3 vFragPos;
in vec2 vTexCoord;
in mat3 vTBN;

out vec4 FragColor;

struct Material {
	vec3 tint;
	float roughness;
	float metallic;
    float emission;
};

struct DirLight {
    vec3 direction;
    float intensity;
    vec3 color;
    float _pad;
};

struct PointLight {
    vec3  position;
    float radius;
    vec3  color;
    float intensity;
};

layout(binding = 0) uniform sampler2D uAlbedo;
layout(binding = 1) uniform sampler2D uNormal;
layout(binding = 2) uniform sampler2D uPBR;
layout(binding = 3) uniform sampler2D uEmissive;
uniform Material  uMaterial;

layout(std140, binding = 0) uniform FrameData {
    mat4 uView;
    mat4 uProj;
    vec3 uViewPos;
    float uTime;
};

layout(std140, binding = 1) uniform LightData {
    vec3 uAmbient;
    float _pad0;
    DirLight uSun;
    int uLightCount;
    PointLight uLights[MAX_POINT_LIGHTS];
};

// GGX / Trowbridge-Reitz Normal Distribution
float distributionGGX(vec3 N, vec3 H, float roughness) {
    float a  = roughness * roughness;
    float a2 = a * a;
    float NdotH  = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;

    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;
    return a2 / max(denom, 0.0000001);
}

// Smith's Schlick-GGX Geometry Function
float geometrySchlickGGX(float NdotV, float roughness) {
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;
    return NdotV / (NdotV * (1.0 - k) + k);
}

float geometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    return geometrySchlickGGX(NdotV, roughness) * geometrySchlickGGX(NdotL, roughness);
}

// Fresnel-Schlick Approximation
vec3 fresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

float quantize(float value, float steps)
{
    return floor(value * steps) / steps;
}

vec3 evalLight(vec3 N, vec3 V, vec3 L, vec3 radiance, vec3 albedo, float roughness, float metallic, vec3 F0) {
    vec3  H     = normalize(V + L);
    float NdotL = max(dot(N, L), 0.0);
    NdotL = quantize(NdotL, 4.0);
    if (NdotL <= 0.0) return vec3(0.0);

    float D = distributionGGX(N, H, roughness);
    float G = geometrySmith(N, V, L, roughness);
    vec3  F = fresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3  numerator   = D * G * F;
    float denominator = 4.0 * max(dot(N, V), 0.0) * NdotL + 0.0001;
    vec3  specular    = numerator / denominator;

    vec3 kS = F;
    vec3 kD = (vec3(1.0) - kS) * (1.0 - metallic);

    return (kD * albedo / PI + specular) * radiance * NdotL;
}

void main() {
	// Convert sRGB albedo texture to linear space for physically accurate lighting
    vec4 albedoSample = texture(uAlbedo, vTexCoord);
    vec3 albedo       = pow(albedoSample.rgb, vec3(2.2)) * uMaterial.tint;
	
	vec3  orm       = texture(uPBR, vTexCoord).rgb;
    float ao        = orm.r;
    float roughness = clamp(orm.g * uMaterial.roughness, 0.04, 1.0);
    float metallic  = clamp(orm.b * uMaterial.metallic,  0.0,  1.0);

    // Tangent-space normal -> World-space normal
    vec3 tangentNormal = texture(uNormal, vTexCoord).rgb * 2.0 - 1.0;
    vec3 N = normalize(vTBN * tangentNormal);
    vec3 V = normalize(uViewPos - vFragPos);

    // Base reflectivity (0.04 for dielectrics, albedo tint for metals)
    vec3 F0 = mix(vec3(0.04), albedo, metallic);

    vec3 Lo = vec3(0.0);

    // 1. Directional Light (uDirLight.direction points from light -> surface)
    vec3 L_dir        = normalize(-uSun.direction);
    vec3 dirRadiance  = uSun.color * uSun.intensity;
    Lo += evalLight(N, V, L_dir, dirRadiance, albedo, roughness, metallic, F0);

    // 2. Point Lights
    for (int i = 0; i < uLightCount; i++) {
        vec3  toLight  = uLights[i].position - vFragPos;
        float distance = length(toLight);
        if (distance >= uLights[i].radius) continue;

        vec3 L = toLight / distance;

        // Smooth windowed inverse-square attenuation
        float ratio       = distance / uLights[i].radius;
        float window      = clamp(1.0 - ratio * ratio * ratio * ratio, 0.0, 1.0);
        float attenuation = (window * window) / (distance * distance + 1.0);

        vec3 radiance = uLights[i].color * uLights[i].intensity * attenuation;
        Lo += evalLight(N, V, L, radiance, albedo, roughness, metallic, F0);
    }

    // Convert sRGB emissive texture to linear space and scale by HDR strength
    vec3 emissiveSample = pow(texture(uEmissive, vTexCoord).rgb, vec3(2.2));
    vec3 emissive = emissiveSample * uMaterial.tint * uMaterial.emission; 

    // 3. Ambient + Tone Mapping + Gamma Correction
    vec3 ambient = uAmbient * vec3(1.0) * albedo * ao;
    vec3 color   = ambient + Lo + emissive;

    // Reinhard tone mapping & sRGB output
    //color = color / (color + vec3(1.0));
    //color = pow(color, vec3(1.0 / 2.2));
    color = vec3(1.0) - exp(-color * 1.5);
    color = pow(color, vec3(1.0 / 2.2));

	FragColor = vec4(color, albedoSample.a);
}