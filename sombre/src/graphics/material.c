#include "material.h"

Shader* shader_default = NULL;

static Texture default_albedo;
static Texture default_normal;
static Texture default_pbr;
static Texture default_emissive;

static vec3 default_tint = { 1.0f, 1.0f, 1.0f };
static float default_roughness = 0.4f;
static float default_metallic = 0.0f;
static float default_emission = 0.0f;

void material_init() {
	shader_default = shader_create("assets/shaders/basic.vert", "assets/shaders/basic.frag");
	
	default_albedo = texture_create("assets/textures/default_albedo.png");
	default_normal = texture_create("assets/textures/default_normal.png");
	default_pbr = texture_create("assets/textures/default_pbr.png");
	default_emissive = texture_create("assets/textures/default_pbr.png");
}

void material_close() {
	shader_destroy(shader_default);
	shader_default = NULL;
}

static Texture* get_default_texture(const char* sampler) {
	if (strcmp(sampler, "uNormal")		== 0) return &default_normal;
	if (strcmp(sampler, "uPBR")			== 0) return &default_pbr;
	if (strcmp(sampler, "uEmissive")	== 0) return &default_pbr;
	return &default_albedo;
}

Material material_create(Shader* shader) {
	Material mat = { 0 };

	if (!shader) shader = shader_default;
	mat.shader = shader;

	if (shader->uniform_count > 0) {
		mat.param_count = shader->uniform_count;
		mat.params = calloc((size_t)mat.param_count, sizeof(MaterialParam));

		for (int i = 0; i < mat.param_count; i++) {
			const ShaderUniform* u = &shader->uniforms[i];
			mat.params[i].location = u->location;
			mat.params[i].type = u->type;

			// defaults for pbr (basic shader)
			if (strcmp(u->name, "uMaterial.tint") == 0 && u->type == GL_FLOAT_VEC3)
				glm_vec3_copy(default_tint, mat.params[i].value.v3);
			else if (strcmp(u->name, "uMaterial.roughness") == 0 && u->type == GL_FLOAT)
				mat.params[i].value.f = default_roughness;
			else if (strcmp(u->name, "uMaterial.metallic") == 0 && u->type == GL_FLOAT)
				mat.params[i].value.f = default_metallic;
			else if (strcmp(u->name, "uMaterial.emission") == 0 && u->type == GL_FLOAT)
				mat.params[i].value.f = default_emission;
		}
	}

	if (shader->sampler_count > 0) {
		mat.texture_count = shader->sampler_count;
		mat.textures = calloc((size_t)mat.texture_count, sizeof(MaterialTexture));

		for (int i = 0; i < mat.texture_count; i++) {
			const ShaderSampler* s = &shader->samplers[i];
			mat.textures[i].unit = s->unit;
			mat.textures[i].texture = get_default_texture(s->name);
		}
	}

	return mat;
}

void material_bind(const Material* mat) {
	if (mat == NULL) return;

	for (int i = 0; i < mat->param_count; i++) {
		const MaterialParam* p = &mat->params[i];
		switch (p->type) {
		case GL_INT: case GL_BOOL:
			shader_set_int(p->location, p->value.i);
			break;
		case GL_FLOAT: 
			shader_set_float(p->location, p->value.f);
			break;
		case GL_FLOAT_VEC2:
			shader_set_vec2(p->location, p->value.v2);
			break;
		case GL_FLOAT_VEC3:
			shader_set_vec3(p->location, p->value.v3);
			break;
		case GL_FLOAT_VEC4:
			shader_set_vec4(p->location, p->value.v4);
			break;
		default:
			break;
		}
	}

	for (int i = 0; i < mat->texture_count; i++) {
		const MaterialTexture* t = &mat->textures[i];
		if (mat->textures[i].texture)
			texture_bind(t->texture, t->unit);
	}
}

void material_destroy(Material* mat) {
	if (mat == NULL) return;
	free(mat->params);
	free(mat->textures);
	mat->params = NULL;
	mat->textures = NULL;
	mat->param_count = 0;
	mat->texture_count = 0;
}

static int find_param_idx(const Material* mat, const char* name) {
	if (mat == NULL || mat->shader == NULL) return -1;

	for (int i = 0; i < mat->shader->uniform_count; i++)
		if (strcmp(mat->shader->uniforms[i].name, name) == 0) return i;

	return -1;
}

void material_set_texture(Material* mat, const char* name, Texture* tex) {
	if (mat == NULL || mat->shader == NULL) return;

	for (int i = 0; i < mat->shader->sampler_count; i++)
		if (strcmp(mat->shader->samplers[i].name, name) == 0) {
			mat->textures[i].texture = tex ? tex : get_default_texture(name);
			return;
		}
}

void material_set_int(Material* mat, const char* name, int value) {
	int idx = find_param_idx(mat, name);
	if (idx != -1) mat->params[idx].value.i = value;
}
void material_set_float(Material* mat, const char* name, float value) {
	int idx = find_param_idx(mat, name);
	if (idx != -1) mat->params[idx].value.f = value;
}
void material_set_vec2(Material* mat, const char* name, vec2 value) {
	int idx = find_param_idx(mat, name);
	if (idx != -1) glm_vec2_copy(value, mat->params[idx].value.v2);
}
void material_set_vec3(Material* mat, const char* name, vec3 value) {
	int idx = find_param_idx(mat, name);
	if (idx != -1) glm_vec3_copy(value, mat->params[idx].value.v3);
}
void material_set_vec4(Material* mat, const char* name, vec4 value) {
	int idx = find_param_idx(mat, name);
	if (idx != -1) glm_vec4_copy(value, mat->params[idx].value.v4);
}