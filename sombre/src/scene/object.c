#include "object.h"

Object object_create(Mesh* mesh) {
	Object obj = { 0 };

	obj.mesh = mesh;
	glm_vec3_zero(obj.pos);
	glm_vec3_zero(obj.rot);
	glm_vec3_one(obj.scale);
	glm_mat4_identity(obj.model);
	obj.dirty = false;

	return obj;
}

void object_draw(const Object* obj) {
	if (!obj || !obj->mesh || !obj->material) return;
	mesh_draw(obj->mesh);
}

void object_update_model(Object* obj) {
	if (!obj->dirty) return;

	glm_mat4_identity(obj->model);
	glm_translate(obj->model, obj->pos);

	glm_rotate_x(obj->model, obj->rot[0], obj->model);
	glm_rotate_y(obj->model, obj->rot[1], obj->model);
	glm_rotate_z(obj->model, obj->rot[2], obj->model);

	glm_scale(obj->model, obj->scale);
	obj->dirty = false;
}

void object_set_pos(Object* obj, vec3 pos) {
	glm_vec3_copy(pos, obj->pos);
	obj->dirty = true;
}

void object_set_rot(Object* obj, vec3 rot) {
	glm_vec3_copy(rot, obj->rot);
	obj->dirty = true;
}

void object_set_scale(Object* obj, vec3 scale) {
	glm_vec3_copy(scale, obj->scale);
	obj->dirty = true;
}

void object_set_material(Object* obj, Material* mat) {
	obj->material = mat;
}


// basic object update functions
void obj_rotating_update(Object* obj, float dt) {
	vec3 next_rot = {
		obj->rot[0] + 0.5f * dt,
		obj->rot[1] + 1.0f * dt,
		obj->rot[2]
	};
	object_set_rot(obj, next_rot);
}