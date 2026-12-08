#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/glad.h>

typedef struct {
	GLuint id;
	int width;
	int height;
} Texture;

Texture texture_create(const char* path);
void texture_bind(const Texture* tex, GLuint slot);
void texture_destroy(Texture* tex);

#endif