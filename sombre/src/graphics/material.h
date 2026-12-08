#ifndef MATERIAL_H
#define MATERIAL_H

#include <glad/glad.h>
#include <cglm/cglm.h>
#include "texture.h"
#include "shader.h"

typedef union {
	int i;
	float f;
	vec2 v2;
	vec3 v3;
	vec4 v4;
} UniformValue;

typedef struct {
	GLint location;
	GLenum type;
	UniformValue value;
} MaterialParam;

typedef struct {
	Texture* texture;
	int unit;
} MaterialTexture;

typedef struct {
	Shader* shader;

	MaterialParam* params;
	int param_count;

	MaterialTexture* textures;
	int texture_count;
} Material;

extern Shader* shader_default;

void material_init();
void material_close();

Material material_create(Shader* shader);
void material_bind(const Material* mat);
void material_destroy(Material* mat);

void material_set_texture(Material* mat, const char* name, Texture* tex);
void material_set_int(Material* mat, const char* name, int value);
void material_set_float(Material* mat, const char* name, float value);
void material_set_vec2(Material* mat, const char* name, vec2 value);
void material_set_vec3(Material* mat, const char* name, vec3 value);
void material_set_vec4(Material* mat, const char* name, vec4 value);

#endif