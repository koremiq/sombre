#version 420 core

in vec2 vTexCoord;

out vec4 FragColor;

struct Material {
	vec3 tint;
	float roughness;
	float metallic;
};

layout(binding = 0) uniform sampler2D uAlbedo;
layout(binding = 1) uniform sampler2D uNormal;
layout(binding = 2) uniform sampler2D uPBR;
uniform Material  uMaterial;

void main() {
	vec4 albedo = texture(uAlbedo, vTexCoord);
	vec3 orm	= texture(uPBR, vTexCoord).rgb;
	
	albedo.rgb	   *= uMaterial.tint;
	float ao		= orm.r;
	float roughness = orm.g * uMaterial.roughness;
	float metallic  = orm.b * uMaterial.metallic;

	FragColor = albedo;
}