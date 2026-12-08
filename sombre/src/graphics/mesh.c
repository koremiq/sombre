#include "mesh.h"
#include <SDL3/SDL.h>

#define VB_MAGIC "VB01"

Mesh mesh_create(const float* vertices, size_t vertex_count, const uint32_t* indices, size_t index_count, const VertexAttrib* attribs, size_t attrib_count) {
	Mesh mesh = { 0 };
	mesh.vertex_count = (GLsizei)vertex_count;
	mesh.index_count = (GLsizei)index_count;

	// calc stride
	size_t vals_per_vertex = 0;
	for (size_t i = 0; i < attrib_count; i++)
		vals_per_vertex += (size_t)attribs[i].count;

	GLsizei stride = (GLsizei)(vals_per_vertex * sizeof(float));

	// generate vbo
	glGenVertexArrays(1, &mesh.vao);
	glGenBuffers(1, &mesh.vbo);

	glBindVertexArray(mesh.vao);
	glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
	glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(vertex_count * (size_t)stride), vertices, GL_STATIC_DRAW);

	if (indices != NULL && index_count > 0) {
		glGenBuffers(1, &mesh.ebo);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ebo);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)(index_count * sizeof(GLuint)), indices, GL_STATIC_DRAW);
	}

	size_t offset_vals = 0;
	for (size_t i = 0; i < attrib_count; i++) {
		glVertexAttribPointer(
			attribs[i].location, attribs[i].count,
			GL_FLOAT, GL_FALSE,
			stride, (void*)(offset_vals * sizeof(float))
		);
		glEnableVertexAttribArray(attribs[i].location);
		offset_vals += (size_t)attribs[i].count;
	}

	glBindVertexArray(0);
	return mesh;
}

void mesh_draw(const Mesh* mesh) {
	glBindVertexArray(mesh->vao);
	if (mesh->index_count > 0)
		glDrawElements(GL_TRIANGLES, mesh->index_count, GL_UNSIGNED_INT, 0);
	else
		glDrawArrays(GL_TRIANGLES, 0, mesh->vertex_count);
}

void mesh_destroy(Mesh* mesh) {
	if (mesh->vao != 0) glDeleteVertexArrays(1, &mesh->vao);
	if (mesh->vbo != 0) glDeleteBuffers(1, &mesh->vbo);
	if (mesh->ebo != 0) glDeleteBuffers(1, &mesh->ebo);

	*mesh = (Mesh){ 0 };
}

Mesh mesh_load(const char* path) {
	Mesh empty = { 0 };

	size_t file_size = 0;
	uint8_t* data = SDL_LoadFile(path, &file_size);

	if (data == NULL) {
		SDL_Log("Failed to load .vb file (%s)! SDL Error: %s", path, SDL_GetError());
		return empty;
	}

	if (file_size < sizeof(VbHeader)) {
		SDL_Log("Failed to load .vb file (%s)! File too small\n", path);
		SDL_free(data);
		return empty;
	}

	const VbHeader* header = (const VbHeader*)data;
	if (memcmp(header->magic, VB_MAGIC, 4) != 0) {
		SDL_Log("Failed to load .vb file (%s)! Invalid .vb magic\n", path);
		SDL_free(data);
		return empty;
	}

	size_t attribs_size = header->attrib_count * sizeof(VertexAttrib);
	size_t expected_size = sizeof(VbHeader) + attribs_size + header->vertex_size + header->index_size;

	if (expected_size > file_size) {
		SDL_Log("Failed to load .vb file (%s)! Truncated file\n", path);
		SDL_free(data);
		return empty;
	}

	const uint8_t* ptr = data + sizeof(VbHeader);
	const VertexAttrib* attribs = (const VertexAttrib*)ptr;
	const float* vertices		= (const float*)(ptr + attribs_size);
	const GLuint* indices		= (header->index_count > 0) ? (const GLuint*)(ptr + attribs_size + header->vertex_size) : NULL;

	Mesh mesh = mesh_create(vertices, header->vertex_count, indices, header->index_count, attribs, header->attrib_count);

	SDL_free(data);
	return mesh;
}