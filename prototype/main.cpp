#include "glad/glad.h"
#include <assimp/aabb.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <SDL3/SDL.h>

#include "backends/imgui_impl_sdl3.h"

#include "engine/include/ecs_core/component_manager.hpp"
#include "engine/include/ecs_core/entity_manager.hpp"

#include "engine/include/components/transform.hpp"
#include "engine/include/components/mesh.hpp"
#include "engine/include/components/camera.hpp"

#include "engine/include/renderer/model_loader.hpp"
#include "engine/include/renderer/interface.hpp"
#include "engine/include/renderer/shader.hpp"

#include "engine/include/core_system/orbit_camera_system.hpp"
#include "engine/include/core_system/window.hpp"
#include "engine/include/core_system/loop_cycle.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>

// Light Data
//glm::vec3 lightPos = glm::vec3(-3.0f, 3.0f, 2.0f);

/**
 * TEST BLOCK is code that will be temporary
 * It can be removed completely if needed
 * or replaced, do whatever you want with it
 * 
 *  - Isaiah 
 */

int main() {

    SDL_Window * window = nullptr;
    SDL_GLContext glContext;

    Window::createWindow(&window, glContext);
    GuiInterface::createInterface(window, &glContext);
    unsigned int shaderProgram = Shader::createShader(
                                "assets/shaders/vertex_shader.glsl",
                                "assets/shaders/fragment_shader.glsl");
    
    //=--------------TEST BLOCK--------------=//
    // Initialize entity manager and create 100 cube entities
    EntityManager manager;
    ComponentManager components;

    ModelLoader modelLoader(shaderProgram);

    // Create camera entity and attach components
    const Entity cameraEntity = manager.CreateEntity();
    components.AddComponent<Camera>(cameraEntity);
    components.AddComponent<OrbitCamera>(cameraEntity);
    components.AddComponent<ActiveCamera>(cameraEntity);
    components.AddComponent<Transform>(
        cameraEntity,
        0.0f, 0.0f, 5.0f,
        0.0f, 0.0f, 0.0f,
        1.0f, 1.0f, 1.0f
    );
    OrbitCameraSystem orbitCameraSystem;

    const int numCubes = 100;
    // Creating each cube with a random color assinged
    for(int i = 0; i < numCubes; ++i) {
        Entity cube = manager.CreateEntity();

        // Organizing cubes into a grid like layout
        int col = i % 10;
        int row = i / 10;
        
        // Aligns the cubes to fit into the scene
        float x = (col - 4.5f) * 0.5f; 
        float y = (row - 4.5f) * 0.38f; 
        float z = ((i % 5) - 2.0f) * 0.15f;

        // Random color is assinged 
        glm::vec3 randomColor(
            0.2f + static_cast<float>(rand()) / RAND_MAX * 0.8f,
            0.2f + static_cast<float>(rand()) / RAND_MAX * 0.8f,
            0.2f + static_cast<float>(rand()) / RAND_MAX * 0.8f
        );

        components.AddComponent<Transform>(cube, x, y, z, 0.0f, static_cast<float>(i * 10), 0.0f, 0.3f, 0.3f, 0.3f);
        components.AddComponent<Mesh>(cube, nullptr, nullptr, randomColor);
        modelLoader.LoadModel("assets/models/fish/model.obj", components.GetComponent<Mesh>(cube));
    }
    //=--------------------------------------=//

    // Run the main loop cycle until the window is closed
    LoopCycle::Context loopContext{
        window,
        shaderProgram,
        manager,
        components,
        modelLoader,
        orbitCameraSystem
    };
    LoopCycle::loop(loopContext);

    GuiInterface::destroyInterface();
    SDL_GL_DestroyContext(glContext);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}