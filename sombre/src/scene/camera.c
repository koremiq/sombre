#include "camera.h"
#include <SDL3/SDL.h>

void camera_init(Camera* cam) {
	// set defaults
	glm_vec3_copy((vec3) { 0.0f, 0.0f,	3.0f }, cam->pos);
	glm_vec3_copy((vec3) { 0.0f, 0.0f, -1.0f }, cam->dir);
	glm_vec3_copy((vec3) { 0.0f, 1.0f,	0.0f }, cam->up);

	cam->yaw			= -90.0f;
	cam->pitch			= 0.0f;
	cam->sensitivity	= 0.1f;

	cam->speed	= 5.0f;
	cam->fov	= 70.0f;
	cam->znear	= 0.1f;
	cam->zfar	= 1000.0f;

	// initialise view and projection matrix
	glm_mat4_identity(cam->view);
	glm_mat4_identity(cam->proj);
}

void camera_move(Camera* cam, float dt) {
	const bool* keys = SDL_GetKeyboardState(NULL);
	vec3 mov = GLM_VEC3_ZERO_INIT;

	vec3 normal;
	glm_vec3_crossn(cam->dir, cam->up, normal);

	if (keys[SDL_SCANCODE_W])		glm_vec3_add(mov, cam->dir, mov);
	if (keys[SDL_SCANCODE_S])		glm_vec3_sub(mov, cam->dir, mov);
	if (keys[SDL_SCANCODE_D])		glm_vec3_add(mov, normal, mov);
	if (keys[SDL_SCANCODE_A])		glm_vec3_sub(mov, normal, mov);
	if (keys[SDL_SCANCODE_SPACE])	glm_vec3_add(mov, cam->up, mov);
	if (keys[SDL_SCANCODE_LSHIFT])	glm_vec3_sub(mov, cam->up, mov);

	if (glm_vec3_norm2(mov) > 0.0f) {
		glm_vec3_normalize(mov);
		glm_vec3_scale(mov, cam->speed * dt, mov);
		glm_vec3_add(cam->pos, mov, cam->pos);
	}
}

void camera_look(Camera* cam, float dx, float dy) {
	cam->yaw   += dx * cam->sensitivity;
	cam->pitch -= dy * cam->sensitivity;
	cam->pitch	= glm_clamp(cam->pitch, -89.99f, 89.99f);

	// deg2rad
	float _yaw = glm_rad(cam->yaw);
	float _pitch = glm_rad(cam->pitch);

	vec3 dir = {
		cosf(_yaw) * cosf(_pitch),
		sinf(_pitch),
		sinf(_yaw) * cosf(_pitch)
	};
	glm_vec3_normalize_to(dir, cam->dir);
}

void camera_update(Camera* cam, float aspect) {
	vec3 target;
	glm_vec3_add(cam->pos, cam->dir, target);
	glm_lookat(cam->pos, target, cam->up, cam->view);
	glm_perspective(glm_rad(cam->fov), aspect, cam->znear, cam->zfar, cam->proj);
}