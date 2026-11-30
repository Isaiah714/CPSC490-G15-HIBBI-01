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

 /**
  * Code labeled for loop cycle will get moved
  * into the loop cycle file when the it is 
  * implemented successfully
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
    
    //=--------------For loop cycle eventually--------------=//
    bool isRunning = true;
    SDL_Event event;
    //=-----------------------------------------------------=//
    
    //=--------------TEST BLOCK--------------=//
    // Initialize entity manager and create 100 cube entities
    EntityManager manager;
    ComponentManager components;

    ModelLoader modelLoader(shaderProgram);
    modelLoader.hasTexture = true;

    // Create camera entity and attach components
    const Entity cameraEntity = manager.CreateEntity();
    components.AddComponent<Camera>(cameraEntity);
    components.AddComponent<OrbitCamera>(cameraEntity);
    components.AddComponent<ActiveCamera>(cameraEntity);
    components.AddComponent<Texture>(cameraEntity);
    components.AddComponent<Transform>(
        cameraEntity,
        0.0f, 0.0f, 5.0f,
        0.0f, 0.0f, 0.0f,
        1.0f, 1.0f, 1.0f
    );
    OrbitCameraSystem orbitCameraSystem;

    unsigned int cubeTexID = modelLoader.loadTexture("assets/textures/Dark_Cloudy_Sky.jpg");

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
        components.AddComponent<Mesh>(cube, cubeVertexList, cubeIndexList, randomColor);
        components.AddComponent<Texture>(cube, cubeTexID);
        modelLoader.SetupMesh(components.GetComponent<Mesh>(cube));
    }
    //=--------------------------------------=//

    //=--------------For loop cycle eventually--------------=//
    // Variable needed for delta time
    Uint64 lastTime = SDL_GetTicks();

    while (isRunning) {
        // Gives frame rate independency, prevents hardware from speeding up animations.
        Uint64 currentTime = SDL_GetTicks();
        float deltaTime = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);
            // Capture mouse inputs
            if (!ImGui::GetIO().WantCaptureMouse || event.type == SDL_EVENT_MOUSE_MOTION || event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
                // Process mouse inputs for orbital camera system
                orbitCameraSystem.ProcessEvent(components, event);
            }
            if (event.type == SDL_EVENT_QUIT) {
                isRunning = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_ESCAPE) {
                    isRunning = false; // Press ESC to quit
                }
            }
        }

    //=-----------------------------------------------------=//

        //=--------------TEST BLOCK--------------=//
        // Get current window size and pass to camera data
        int drawableWidth = 0;
        int drawableHeight = 0;
        SDL_GetWindowSizeInPixels(window, &drawableWidth, &drawableHeight);
        glViewport(0, 0, drawableWidth, drawableHeight);
        
        // Update the orbital camera system
        orbitCameraSystem.Update(components, drawableWidth, drawableHeight);
        // Get all entities to give a simple rotation animation
        auto entities = components.GetEntitiesWith<Transform, Mesh>();
        int i = 0;
        float totalTime = currentTime * 0.001f;
        for(Entity entity : entities) {
            auto & transform = components.GetComponent<Transform>(entity);

            transform.xRot += 10.0f * deltaTime;
            transform.yRot += 35.0f * deltaTime;
            transform.zRot += std::sin(totalTime + i) * 0.0003f;

            i++;
        }
        //=--------------------------------------=//

        glClearColor(0.12f, 0.20f, 0.25f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(shaderProgram);
        
        //=--------------TEST BLOCK--------------=//
        // Get the active camera or throw error if there is none
        const std::vector<Entity>& camera = components.GetEntitiesWith<Camera, ActiveCamera, Transform>();
        if (camera.empty()) throw std::invalid_argument("No active camera exists!");
        // Model matrix with cube rotated 45 degrees
        // Get all entities with transform components, and render them
        for (Entity entity : entities) {
            auto& transform = components.GetComponent<Transform>(entity);
            auto& mesh = components.GetComponent<Mesh>(entity);
            auto& texture = components.GetComponent<Texture>(entity);

            modelLoader.DrawMesh(transform, mesh, components.GetComponent<Camera>(camera[0]), texture);
        }
        //=--------------------------------------=//

        GuiInterface::displayInterface(manager, components, modelLoader, entities);

        SDL_GL_SwapWindow(window);
    }

    GuiInterface::destroyInterface();
    SDL_GL_DestroyContext(glContext);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
