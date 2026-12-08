#include "scene.h"
#include "object.h"
#include "graphics/shader.h"
#include "graphics/material.h"

typedef struct {
	mat4 view;
	mat4 proj;
	vec3 view_pos;
	float time;
} FrameUBO;

typedef struct {
	vec3 ambient;
	float _pad;
	DirLight sun;
	int light_count;
	float _pad1[3];
	PointLight lights[MAX_POINT_LIGHTS];
} LightUBO;

void scene_init(Scene* scene) {
	scene->objects	= NULL;
	scene->count	= 0;
	scene->capacity = 0;

	// default scene light (sun)
	glm_vec3_copy((vec3) { -0.4f, -1.0f, -0.3f }, scene->sun.dir);
	glm_vec3_normalize(scene->sun.dir);
	glm_vec3_one(scene->sun.color);
	scene->sun.intensity = 2.5f;

	scene->light_count = 0;
	glm_vec3_copy((vec3) { 0.5f, 0.6f, 0.8f }, scene->ambient);

	// Create and bind FrameUBO (binding = 0)
	glGenBuffers(1, &scene->frame_ubo);
	glBindBuffer(GL_UNIFORM_BUFFER, scene->frame_ubo);
	glBufferData(GL_UNIFORM_BUFFER, sizeof(FrameUBO), NULL, GL_DYNAMIC_DRAW);
	glBindBufferBase(GL_UNIFORM_BUFFER, UBO_BINDING_FRAME, scene->frame_ubo);

	// Create and bind LightUBO (binding = 1)
	glGenBuffers(1, &scene->light_ubo);
	glBindBuffer(GL_UNIFORM_BUFFER, scene->light_ubo);
	glBufferData(GL_UNIFORM_BUFFER, sizeof(LightUBO), NULL, GL_DYNAMIC_DRAW);
	glBindBufferBase(GL_UNIFORM_BUFFER, UBO_BINDING_LIGHT, scene->light_ubo);

	glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void scene_add(Scene* scene, Object* obj) {
	if (scene->count >= scene->capacity) {
		size_t new_capacity = (scene->capacity == 0) ? 4 : scene->capacity * 2;
		Object** new_objects = realloc(scene->objects, new_capacity * sizeof(Object*));
		if (!new_objects) return;

		scene->objects = new_objects;
		scene->capacity = new_capacity;
	}

	scene->objects[scene->count++] = obj;
}

void scene_remove(Scene* scene, Object* obj) {
	for (size_t i = 0; i < scene->count; i++) {
		if (scene->objects[i] != obj) continue;
		scene->objects[i] = scene->objects[scene->count - 1];
		scene->count--;
		return;
	}
}

void scene_add_pl(Scene* scene, PointLight light) {
	if (scene->light_count >= MAX_POINT_LIGHTS) {
		SDL_Log("Failed to add point light! Max number of lights reached.");
		return;
	}
	scene->lights[scene->light_count++] = light;
}

void scene_update(Scene* scene, float dt) {
	for (size_t i = 0; i < scene->count; i++) {
		Object* obj = scene->objects[i];
		if (obj && obj->update) obj->update(obj, dt);
	}
}

static void scene_set_ubos(const Scene* scene, const Camera* cam) {
	FrameUBO frame_data = { 0 };
	glm_mat4_copy((vec4*)cam->view, frame_data.view);
	glm_mat4_copy((vec4*)cam->proj, frame_data.proj);
	glm_vec3_copy((float*)cam->pos, frame_data.view_pos);
	frame_data.time = (float)SDL_GetTicks() * 0.001f;

	glBindBuffer(GL_UNIFORM_BUFFER, scene->frame_ubo);
	glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(FrameUBO), &frame_data);

	LightUBO light_data = { 0 };
	glm_vec3_copy((float*)scene->ambient, light_data.ambient);
	light_data.sun = scene->sun;
	light_data.light_count = (int)scene->light_count;
	memcpy(light_data.lights, scene->lights, sizeof(scene->lights)); 

	glBindBuffer(GL_UNIFORM_BUFFER, scene->light_ubo);
	glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(LightUBO), &light_data);

	glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void scene_draw(Scene* scene, Camera* cam) {
	scene_set_ubos(scene, cam);

	const Shader* active_shader = NULL;
	const Material* active_material = NULL;

	for (size_t i = 0; i < scene->count; i++) {
		Object* obj = scene->objects[i];
		if (!obj || !obj->mesh || !obj->material || !obj->material->shader) continue;

		if (obj->material->shader != active_shader) {
			active_shader = obj->material->shader;
			shader_use(active_shader);
			active_material = NULL;
		}

		if (obj->material != active_material) {
			active_material = obj->material;
			material_bind(active_material);
		}

		object_update_model(obj);
		shader_set_mat4(active_shader->model, obj->model);
		object_draw(obj);
	}
}

void scene_destroy(Scene* scene) {
	free(scene->objects);
	scene->objects	= NULL;
	scene->count	= 0;
	scene->capacity = 0;

	if (scene->frame_ubo) glDeleteBuffers(1, &scene->frame_ubo);
	if (scene->light_ubo) glDeleteBuffers(1, &scene->light_ubo);
}