#ifndef SCENE_H
#define SCENE_H

#include "camera.h"
#include "object.h"
#include "light.h"
#include "graphics/shader.h"

#include <stddef.h>

typedef struct {
	Object** objects;
	size_t count;
	size_t capacity;

	DirLight sun;
	PointLight lights[MAX_POINT_LIGHTS];
	size_t light_count;

	vec3 ambient;

	GLuint frame_ubo;
	GLuint light_ubo;
} Scene;

void scene_init(Scene* scene);
void scene_add(Scene* scene, Object* obj);
void scene_remove(Scene* scene, Object* obj);
void scene_add_pl(Scene* scene, PointLight light);
void scene_update(Scene* scene, float dt);
void scene_draw(Scene* scene, Camera* cam);
void scene_destroy(Scene* scene);

#endif