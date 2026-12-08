#ifndef MESH_H
#define MESH_H

#include <glad/glad.h>
#include <stdint.h>
#include <stddef.h>

typedef struct {
	GLuint vao;
	GLuint vbo;
	GLuint ebo;
	GLsizei vertex_count;
	GLsizei index_count;
} Mesh;

typedef struct {
	GLuint location;
	GLuint count;
} VertexAttrib;

#pragma pack(push, 1)
typedef struct {
	char magic[4];
	uint32_t vertex_count;
	uint32_t vertex_size;
	uint32_t index_count;
	uint32_t index_size;
	uint32_t attrib_count;
} VbHeader;
#pragma pack(pop)

Mesh mesh_create(const float* vertices, size_t vertex_count, const uint32_t* indices, size_t index_count, const VertexAttrib* attribs, size_t attrib_count);
void mesh_draw(const Mesh* mesh);
void mesh_destroy(Mesh* mesh);

Mesh mesh_load(const char* path);

#endif