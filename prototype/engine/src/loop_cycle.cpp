#include "glad/glad.h"

#include "engine/include/core_system/loop_cycle.hpp"

#include <SDL3/SDL.h>
#include "backends/imgui_impl_sdl3.h"

#include "engine/include/components/transform.hpp"
#include "engine/include/components/mesh.hpp"
#include "engine/include/components/camera.hpp"
#include "engine/include/renderer/interface.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace LoopCycle {

  //=------------- 1. Synchronize Time -------------=//
  // Returns seconds elapsed since the previous call. Keeps animation frame rate independent.
  float synchronizeTime(Uint64 & lastTime) {
    Uint64 currentTime = SDL_GetTicks();
    float deltaTime = (currentTime - lastTime) / 1000.0f;
    lastTime = currentTime;

    return std::min(deltaTime, MAX_FRAME_TIME);
  }

  //=------------- 2. Input Processing -------------=//
  void processInput(Context & ctx, bool & isRunning) {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
      ImGui_ImplSDL3_ProcessEvent(&event);

      // Capture mouse inputs
      if (!ImGui::GetIO().WantCaptureMouse ||
          event.type == SDL_EVENT_MOUSE_MOTION ||
          event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
        // Process mouse inputs for orbital camera system
        ctx.orbitCameraSystem.ProcessEvent(ctx.components, event);
      }

      if (event.type == SDL_EVENT_QUIT) {
        isRunning = false;
      }
      if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
        isRunning = false; // Press ESC to quit
      }
    }
  }

  //=------------- Physics placeholder -------------=//
  // Only calculates the value. Apply the returned velocity to an object where you need it.
  glm::vec3 calculatePhysics(const glm::vec3 & currentVelocity, float fixedDt) {
    const glm::vec3 gravity(0.0f, -9.81f, 0.0f);
    return currentVelocity + gravity * fixedDt;
  }

  //=------------- 3. Fixed Simulation -------------=//
  // Called zero or more times per frame, always with the same fixedDt.
  void fixedSimulation(Context & ctx, float fixedDt, float simTime) {
    // Physics value (not applied to anything yet)
    static glm::vec3 velocity(0.0f);
    velocity = calculatePhysics(velocity, fixedDt);
    // TODO: apply `velocity` to a Transform once physics objects exist

    // Simple rotation animation (previously in main's TEST BLOCK)
    auto entities = ctx.components.GetEntitiesWith<Transform, Mesh>();
    int i = 0;
    for (Entity entity : entities) {
      auto & transform = ctx.components.GetComponent<Transform>(entity);

      transform.xRot += 10.0f * fixedDt;
      transform.yRot += 35.0f * fixedDt;
      transform.zRot += std::sin(simTime + i) * 0.0003f;

      i++;
    }
  }

  //=------------- Collision stages -------------=//
  bool detectCollision(Context & ctx) {
    (void)ctx;
    // TODO: real collision detection
    return false;
  }

  void collisionUpdate(Context & ctx) {
    (void)ctx;
    // TODO: resolve / update collision state
  }

  //=------------- 6. Frame Rendering -------------=//
  void renderFrame(Context & ctx) {
    // Get current window size and pass to camera data
    int drawableWidth = 0;
    int drawableHeight = 0;
    SDL_GetWindowSizeInPixels(ctx.window, &drawableWidth, &drawableHeight);
    glViewport(0, 0, drawableWidth, drawableHeight);

    // Update the orbital camera system
    ctx.orbitCameraSystem.Update(ctx.components, drawableWidth, drawableHeight);

    glClearColor(0.12f, 0.20f, 0.25f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(ctx.shaderProgram);

    // Get the active camera or throw error if there is none
    const std::vector<Entity> & camera =
        ctx.components.GetEntitiesWith<Camera, ActiveCamera, Transform>();
    if (camera.empty()) throw std::invalid_argument("No active camera exists!");

    // Render every entity that has a transform and a mesh
    auto entities = ctx.components.GetEntitiesWith<Transform, Mesh>();
    for (Entity entity : entities) {
      auto & transform = ctx.components.GetComponent<Transform>(entity);
      auto & mesh      = ctx.components.GetComponent<Mesh>(entity);

      ctx.modelLoader.DrawMesh(transform, mesh, ctx.components.GetComponent<Camera>(camera[0]));
    }

    GuiInterface::displayInterface(ctx.manager, ctx.components, ctx.modelLoader, entities);

    SDL_GL_SwapWindow(ctx.window);
  }

  //=------------- The cycle -------------=//
  void loop(Context & ctx) {
    bool  isRunning   = true;
    Uint64 lastTime   = SDL_GetTicks();
    float accumulator = 0.0f;
    float simTime     = 0.0f;   // total simulated seconds

    while (isRunning) {
      // 1. Synchronize Time
      float frameTime = synchronizeTime(lastTime);
      accumulator += frameTime;

      // 2. Input Processing
      processInput(ctx, isRunning);

      // 3. Fixed Simulation (catch up in fixed-size steps)
      while (accumulator >= FIXED_TIME_STEP) {
        fixedSimulation(ctx, FIXED_TIME_STEP, simTime);
        accumulator -= FIXED_TIME_STEP;
        simTime     += FIXED_TIME_STEP;
      }

      // 4. Collision Detected?  (follows the diagram: No -> Collision Update, Yes -> straight to render)
      if (!detectCollision(ctx)) {
        // 5. Collision Update
        collisionUpdate(ctx);
      }

      // 6. Frame Rendering
      renderFrame(ctx);
    }
  }
}