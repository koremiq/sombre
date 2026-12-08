#ifndef OBJECT_H
#define OBJECT_H

#include "graphics/mesh.h"
#include "graphics/material.h"
#include "graphics/texture.h"
#include <cglm/cglm.h>

typedef struct Object Object;
typedef void (*ObjectUpdateFn)(Object* obj, float dt);

struct Object {
	Mesh* mesh;
	Material* material;
	mat4 model;

	vec3 pos;
	vec3 rot;
	vec3 scale;
	bool dirty;

	ObjectUpdateFn update;
	void* data;
};

Object object_create(Mesh* mesh);
void object_draw(const Object* obj);
void object_update_model(Object* obj);
//void object_destroy(const Object* obj);

void object_set_pos(Object* obj, vec3 pos);
void object_set_rot(Object* obj, vec3 rot);
void object_set_scale(Object* obj, vec3 scale);
void object_set_material(Object* obj, Material* mat);


// default update functions
void obj_rotating_update(Object* obj, float dt);

#endif