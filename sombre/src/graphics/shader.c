#include "shader.h"
#include <SDL3/SDL.h>

static GLuint shader_compile(GLenum type, const char* path) {
    GLuint success = true;

    size_t file_size = 0;
    char* src = (char*)SDL_LoadFile(path, &file_size);

    if (src == NULL) {
        SDL_Log("Shader failed to load! SDL error: %s\n", SDL_GetError());
        return 0;
    }

    GLuint shader = glCreateShader(type);
    const char* ptr = src;
    glShaderSource(shader, 1, &ptr, NULL);
    glCompileShader(shader);

    SDL_free(src);

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success == false) {
        char log[512];
        glGetShaderInfoLog(shader, 512, NULL, log);
        SDL_Log("Shader failed to compile (%s)! GLSL Error: %s\n", path, log);
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

static bool is_sampler_type(GLenum type) {
    return
        type == GL_SAMPLER_2D ||
        type == GL_SAMPLER_3D ||
        type == GL_SAMPLER_CUBE ||
        type == GL_SAMPLER_2D_SHADOW;
}

static void shader_reflect(Shader* shader) {
    glUseProgram(shader->id);

    //GLuint frame_idx = glGetUniformBlockIndex(shader->id, "FrameData");
    //if (frame_idx != GL_INVALID_INDEX)
    //    glUniformBlockBinding(shader->id, frame_idx, UBO_BINDING_FRAME);

    //GLuint light_idx = glGetUniformBlockIndex(shader->id, "LightData");
    //if (light_idx != GL_INVALID_INDEX)
    //    glUniformBlockBinding(shader->id, light_idx, UBO_BINDING_LIGHT);

    shader->model = glGetUniformLocation(shader->id, "uModel");

    GLint active_count = 0;
    glGetProgramiv(shader->id, GL_ACTIVE_UNIFORMS, &active_count);

    for (GLint i = 0; i < active_count; i++) {
        GLuint ui = (GLuint)i;
        GLint idx = -1;
        glGetActiveUniformsiv(shader->id, 1, &ui, GL_UNIFORM_BLOCK_INDEX, &idx);
        if (idx != -1) continue;

        char name[64];
        GLsizei length = 0;
        GLint size = 0;
        GLenum type = 0;
        glGetActiveUniform(shader->id, ui, sizeof(name), &length, &size, &type, name);

        // strip "[0]" suffix
        char* bracket = strchr(name, '[');
        if (bracket) *bracket = "\0";

        // skip engine reserved uniforms
        if (strcmp(name, "uModel") == 0) continue;

        GLint loc = glGetUniformLocation(shader->id, name);
        if (loc == -1) continue;

        if (is_sampler_type(type)) {
            if (shader->sampler_count >= MAX_SHADER_SAMPLERS) {
                SDL_Log("Warning: max shader samplers reached, ignoring %s! (%u)\n", name, shader->id);
                continue;
            }

            int unit = shader->sampler_count++;
            ShaderSampler* s = &shader->samplers[unit];

            strncpy(s->name, name, sizeof(s->name) - 1);
            s->name[sizeof(s->name) - 1] = "\0";
            s->location = loc;
            s->unit = unit;

            glUniform1i(loc, unit);
        }
        else {
            if (shader->uniform_count >= MAX_SHADER_UNFIORMS) {
                SDL_Log("Warning: max shader uniforms reached, ignoring %s! (%u)\n", name, shader->id);
                continue;
            }

            int unit = shader->uniform_count++;
            ShaderUniform* u = &shader->uniforms[unit];

            strncpy(u->name, name, sizeof(u->name) - 1);
            u->name[sizeof(u->name) - 1] = '\0';
            u->type = type;
            u->location = loc;
        }
    }
}

Shader* shader_create(const char* vert, const char* frag) {
    GLuint vs = shader_compile(GL_VERTEX_SHADER, vert);
    GLuint fs = shader_compile(GL_FRAGMENT_SHADER, frag);
    if (vs == 0 || fs == 0) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        return NULL;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    GLuint success = false;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (success == false) {
        char log[512];
        glGetProgramInfoLog(program, 512, NULL, log);
        SDL_Log("Shader failed to link! GLSL Error: %s\n", log);
        glDeleteProgram(program);
        return NULL;
    }

    Shader* shader = calloc(1, sizeof(Shader));
    shader->id = program;
    shader_reflect(shader);

    return shader;
}

void shader_use(const Shader* shader) {
    glUseProgram(shader ? shader->id : 0);
}

void shader_destroy(Shader* shader) {
    if (!shader) return;
    if (shader->id) glDeleteProgram(shader->id);
    free(shader);
}


void shader_set_int(GLint loc, int value) {
    if (loc != -1) glUniform1i(loc, value);
}
void shader_set_float(GLint loc, float value) {
    if (loc != -1) glUniform1f(loc, value);
}
void shader_set_vec2(GLint loc, vec2 value) {
    if (loc != -1) glUniform2fv(loc, 1, (const float*)value);
}
void shader_set_vec3(GLint loc, vec3 value) {
    if (loc != -1) glUniform3fv(loc, 1, (const float*)value);
}
void shader_set_vec4(GLint loc, vec4 value) {
    if (loc != -1) glUniform4fv(loc, 1, (const float*)value);
}
void shader_set_mat2(GLint loc, mat2 value) {
    if (loc != -1) glUniformMatrix2fv(loc, 1, GL_FALSE, (const float*)value);
}
void shader_set_mat3(GLint loc, mat3 value) {
    if (loc != -1) glUniformMatrix3fv(loc, 1, GL_FALSE, (const float*)value);
}
void shader_set_mat4(GLint loc, mat4 value) {
    if (loc != -1) glUniformMatrix4fv(loc, 1, GL_FALSE, (const float*)value);
}