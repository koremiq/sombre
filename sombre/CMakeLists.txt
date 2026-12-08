find_package(SDL3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(cglm CONFIG REQUIRED)

# Fügen Sie der ausführbaren Datei dieses Projekts eine Quelle hinzu.
add_executable (sombre
	"main.c"
    "src/scene/camera.c"        "src/scene/camera.h" 
    "src/graphics/mesh.c"       "src/graphics/mesh.h"
    "src/scene/object.c"        "src/scene/object.h" 
    "src/scene/scene.c"         "src/scene/scene.h"
    "src/graphics/shader.c"     "src/graphics/shader.h"
    "src/graphics/texture.c"    "src/graphics/texture.h"
    "src/graphics/material.c"   "src/graphics/material.h"
    "src/scene/light.h"
)

target_link_libraries(sombre 
    PRIVATE
        SDL3::SDL3
        OpenGL::GL
        glad::glad
        cglm::cglm
)

target_include_directories(sombre PRIVATE src)
