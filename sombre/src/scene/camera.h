#ifndef CAMERA_H
#define CAMERA_H

#include <cglm/cglm.h>

typedef struct {
    vec3 pos;
    vec3 dir;
    vec3 up;

    float yaw;
    float pitch;
    float sensitivity;

    float speed;
    float fov;
    float znear;
    float zfar;

    mat4 view;
    mat4 proj;
} Camera;

void camera_init(Camera* cam);
void camera_move(Camera* cam, float dt);
void camera_look(Camera* cam, float dx, float dy);
void camera_update(Camera* cam, float aspect);

#endif