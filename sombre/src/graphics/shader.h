#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <cglm/cglm.h>

#define MAX_SHADER_UNFIORMS 32
#define MAX_SHADER_SAMPLERS 8

#define UBO_BINDING_FRAME 0
#define UBO_BINDING_LIGHT 1

typedef struct {
	char name[64];
	GLenum type;
	GLint location;
} ShaderUniform;

typedef struct {
	char name[64];
	GLint location;
	int unit;
} ShaderSampler;

typedef struct {
	GLuint id;
	GLint model;
	ShaderUniform uniforms[MAX_SHADER_UNFIORMS];
	int uniform_count;
	ShaderUniform samplers[MAX_SHADER_SAMPLERS];
	int sampler_count;
} Shader;

Shader* shader_create(const char* vert, const char* frag);
void shader_destroy(Shader* shader);
void shader_use(const Shader* shader);

// uniform helpers
void shader_set_int(GLint loc, int value);
void shader_set_float(GLint loc, float value);
void shader_set_vec2(GLint loc, vec2 value);
void shader_set_vec3(GLint loc, vec3 value);
void shader_set_vec4(GLint loc, vec4 value);
void shader_set_mat2(GLint loc, mat2 value);
void shader_set_mat3(GLint loc, mat3 value);
void shader_set_mat4(GLint loc, mat4 value);

#endif