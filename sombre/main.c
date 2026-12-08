#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <cglm/cglm.h>

#include "graphics/mesh.h"
#include "scene/object.h"
#include "scene/scene.h"
#include "scene/camera.h"
#include "scene/light.h"
#include "graphics/material.h"
#include "graphics/shader.h"

#define SCREEN_WIDTH    1920
#define SCREEN_HEIGHT   1080

static SDL_Window* window = NULL;
static SDL_GLContext screen = NULL;

static bool init() {
	if (SDL_Init(SDL_INIT_VIDEO) == false) {
		SDL_Log("SDL could not initialize! SDL error: %s\n", SDL_GetError());
		return false;
	}

	// set opengl attributes
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

	window = SDL_CreateWindow("Sombre 3D Renderer", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
	if (window == NULL) {
		SDL_Log("Window could not be created! SDL error: %s\n", SDL_GetError());
		return false;
	}

	screen = SDL_GL_CreateContext(window);
	if (screen == NULL) {
		SDL_Log("OpenGL context could not be created! SDL error: %s", SDL_GetError());
		return false;
	}

	if (gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress) == false) {
		SDL_Log("Failed to initialize GLAD!\n");
		return false;
	}

	// sdl & opengl config
	SDL_SetWindowRelativeMouseMode(window, true);
	SDL_GL_SetSwapInterval(1);      // enable vsync

	glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CCW);

	return true;
}

static void close() {
	if (screen != NULL) {
		SDL_GL_DestroyContext(screen);
		screen = NULL;
	}

	if (window != NULL) {
		SDL_DestroyWindow(window);
		window = NULL;
	}

	SDL_Quit();
}

int main(int argc, char* argv[]) {
	int win_w = SCREEN_WIDTH;
	int win_h = SCREEN_HEIGHT;

	if (init() == false) {
		SDL_Log("Unable to initialize program!\n");
		close();
		return 1;
	}

	Camera camera;
	camera_init(&camera);

	Scene scene;
	scene_init(&scene);
	scene.sun.intensity = 1.0;
	glm_vec3_copy((vec3) { 0.35, 0.40, 0.65 }, scene.ambient);
	PointLight lamp = {
		.pos = { 10.0f, 2.5f, 1.5f },
		.color = { 1.0f, 0.0f, 0.4f },
		.intensity = 22.0f,
		.radius = 20.0f
	};
	scene_add_pl(&scene, lamp);

	material_init();
	
	Shader* purpl = shader_create("assets/shaders/purpl.vert", "assets/shaders/purpl.frag");

	Texture gnarpy_tex = texture_create("assets/textures/gnarpy.png");
	Texture anime_tex = texture_create("assets/textures/anime.png");
	Texture nova_tex = texture_create("assets/textures/novabeast.png");


	Texture rock_albedo = texture_create("assets/textures/rock_albedo.png");
	Texture rock_normal = texture_create("assets/textures/rock_normal.png");
	Texture rock_pbr = texture_create("assets/textures/rock_pbr.png");
	Texture metal_albedo = texture_create("assets/textures/metal_albedo.png");
	Texture metal_normal = texture_create("assets/textures/metal_normal.png");
	Texture metal_pbr = texture_create("assets/textures/metal_pbr.png");
	Texture tile_albedo = texture_create("assets/textures/tile_albedo.png");
	Texture tile_normal = texture_create("assets/textures/tile_normal.png");

	Material rock_mat = material_create(shader_default);
	material_set_texture(&rock_mat, "uAlbedo", &rock_albedo);
	material_set_texture(&rock_mat, "uNormal", &rock_normal);
	material_set_texture(&rock_mat, "uPBR", &rock_pbr);

	Material metal_mat = material_create(shader_default);
	material_set_texture(&metal_mat, "uAlbedo", &metal_albedo);
	material_set_texture(&metal_mat, "uNormal", &metal_normal);
	material_set_texture(&metal_mat, "uPBR", &metal_pbr);

	Material tile_mat = material_create(shader_default);
	material_set_texture(&tile_mat, "uAlbedo", &tile_albedo);
	material_set_texture(&tile_mat, "uNormal", &tile_normal);

	// test outside
	Mesh msh_out = mesh_load("assets/models/grass.vb");
	Object obj_out = object_create(&msh_out);
	object_set_material(&obj_out, &rock_mat);
	scene_add(&scene, &obj_out);

	// test base
	Mesh msh_flr = mesh_load("assets/models/test/tfloor.vb");
	Mesh msh_wls = mesh_load("assets/models/test/twalls.vb");
	Mesh msh_top = mesh_load("assets/models/test/troof.vb");
	Mesh msh_plr = mesh_load("assets/models/test/tpillars.vb");
	Mesh msh_spk = mesh_load("assets/models/test/tspikes.vb");
	Mesh msh_tor = mesh_load("assets/models/test/ttorus.vb");
	Mesh msh_pyr = mesh_load("assets/models/test/tpyramids.vb");
	Mesh msh_sph = mesh_load("assets/models/test/tsphere.vb");
	Mesh msh_sps = mesh_load("assets/models/test/tspheres.vb");
	Object obj_flr = object_create(&msh_flr);
	Object obj_wls = object_create(&msh_wls);
	Object obj_top = object_create(&msh_top);
	Object obj_plr = object_create(&msh_plr);
	Object obj_spk = object_create(&msh_spk);
	Object obj_tor = object_create(&msh_tor);
	Object obj_pyr = object_create(&msh_pyr);
	Object obj_sph = object_create(&msh_sph);
	Object obj_sps = object_create(&msh_sps);
	scene_add(&scene, &obj_flr);
	scene_add(&scene, &obj_wls);
	scene_add(&scene, &obj_top);
	scene_add(&scene, &obj_plr);
	scene_add(&scene, &obj_spk);
	scene_add(&scene, &obj_tor);
	scene_add(&scene, &obj_pyr);
	scene_add(&scene, &obj_sph);
	scene_add(&scene, &obj_sps);
	object_set_pos(&obj_pyr, (vec3) {   1.5, 1.0, -14.0 });
	object_set_pos(&obj_sps, (vec3) { -14.0, 2.0, -10.0 });
	object_set_pos(&obj_tor, (vec3) { - 8.0, 5.5,   6.0 });
	object_set_pos(&obj_spk, (vec3) {  12.0, 2.5,   7.0 });
	object_set_material(&obj_flr, &tile_mat);
	object_set_material(&obj_wls, &rock_mat);
	object_set_material(&obj_top, &metal_mat);
	obj_tor.update = obj_rotating_update;


	bool running = true;
	SDL_Event e;

	const double tick_freq = (double)SDL_GetPerformanceFrequency();
	uint64_t last_tick = SDL_GetPerformanceCounter();

	while (running) {
		while (SDL_PollEvent(&e) == true) switch (e.type) {
			case SDL_EVENT_QUIT:
				running = false;
				break;
			case SDL_EVENT_WINDOW_RESIZED:
				win_w = e.window.data1;
				win_h = e.window.data2;
				glViewport(0, 0, win_w, win_h);
				break;
			case SDL_EVENT_MOUSE_MOTION:
				camera_look(&camera, e.motion.xrel, e.motion.yrel);
				break;
			case SDL_EVENT_KEY_DOWN:
				if (e.key.scancode == SDL_SCANCODE_ESCAPE) running = false;
				if (e.key.scancode == SDL_SCANCODE_UP) running = false;
				break;
		}

		uint64_t curr_tick = SDL_GetPerformanceCounter();
		float dt = (float)((double)(curr_tick - last_tick) / tick_freq);
		last_tick = curr_tick;

		float aspect = (win_h > 0) ? ((float)win_w / (float)win_h) : 1.0f;

		camera_move(&camera, dt);
		camera_update(&camera, aspect);
		scene_update(&scene, dt);

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		scene_draw(&scene, &camera);

		SDL_GL_SwapWindow(window);
	}

	scene_destroy(&scene);
	shader_destroy(purpl);
	material_close();
	close();

	return 0;
}