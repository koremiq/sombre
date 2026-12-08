#include "texture.h"

#include <SDL3/SDL.h>

Texture texture_create(const char* path) {
	Texture tex = { 0 };

	SDL_Surface* img = SDL_LoadPNG(path);

	if (img == NULL) {
		SDL_Log("Failed to load texture! SDL Error: %s", SDL_GetError());
		return tex;
	}

	SDL_Surface* surface = SDL_ConvertSurface(img, SDL_PIXELFORMAT_RGBA32);
	SDL_DestroySurface(img);

	if (surface == NULL) {
		SDL_Log("Failed to convert texture! SDL Error: %s", SDL_GetError());
		return tex;
	}

	if (SDL_LockSurface(surface) == false) {
		SDL_Log("Failed to lock texture surface! SDL Error: %s", SDL_GetError());
		SDL_DestroySurface(surface);
		return tex;
	}

	// create opengl texture
	glGenTextures(1, &tex.id);
	glBindTexture(GL_TEXTURE_2D, tex.id);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glPixelStorei(GL_UNPACK_ROW_LENGTH, surface->pitch / 4);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, surface->w, surface->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, surface->pixels);

	glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

	glGenerateMipmap(GL_TEXTURE_2D);

	// Texture parameters
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);	// GL_LINEAR_MIPMAP_LINEAR
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);	// GL_LINEAR

	tex.width = surface->w;
	tex.height = surface->h;

	SDL_UnlockSurface(surface);
	SDL_DestroySurface(surface);

	//glBindTexture(GL_TEXTURE_2D, 0);

	return tex;
}

void texture_bind(const Texture* tex, GLuint slot) {
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(GL_TEXTURE_2D, tex ? tex->id : 0);
}

void texture_destroy(Texture* tex) {
	if (tex->id != 0) {
		glDeleteTextures(1, &tex->id);
		tex->id = 0;
	}

	tex->width = 0;
	tex->height = 0;
}