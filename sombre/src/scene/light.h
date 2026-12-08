#ifndef LIGHT_H
#define LIGHT_H

#include <cglm/cglm.h>

#define MAX_POINT_LIGHTS 16

typedef struct {
	vec3 dir;
	float intensity;
	vec3 color;
	float _pad;
} DirLight;

typedef struct {
	vec3 pos;
	float radius;
	vec3 color;
	float intensity;
} PointLight;

#endif