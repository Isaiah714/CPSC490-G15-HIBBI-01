#ifndef __LOOP_CYCLE__
#define __LOOP_CYCLE__

#include <SDL3/SDL.h>
#include <glm/glm.hpp>

#include "engine/include/ecs_core/component_manager.hpp"
#include "engine/include/ecs_core/entity_manager.hpp"
#include "engine/include/renderer/model_loader.hpp"
#include "engine/include/core_system/orbit_camera_system.hpp"

namespace LoopCycle {

  // Everything the loop needs from main. Created once in main, passed by reference.
  struct Context {
    SDL_Window *         window;
    unsigned int         shaderProgram;
    EntityManager &      manager;
    ComponentManager &   components;
    ModelLoader &        modelLoader;
    OrbitCameraSystem &  orbitCameraSystem;
  };

  // Fixed simulation step (60 updates per second)
  constexpr float FIXED_TIME_STEP = 1.0f / 60.0f;
  // Largest frame time accepted, prevents the "spiral of death" after a stall
  constexpr float MAX_FRAME_TIME  = 0.25f;

  // Runs the whole cycle until the window closes:
  // Synchronize Time -> Input -> Fixed Simulation -> Collision Check -> (Collision Update) -> Render
  void loop(Context & ctx);

  // --- Individual stages (exposed so they can be tested or reused) ---
  float synchronizeTime(Uint64 & lastTime);                       // returns frame delta time in seconds
  void  processInput(Context & ctx, bool & isRunning);
  void  fixedSimulation(Context & ctx, float fixedDt, float simTime);
  void  collisionUpdate(Context & ctx);
  void  renderFrame(Context & ctx);

  // --- Physics placeholders (no physics file yet) ---
  // Calculates the velocity after one fixed step of gravity. Does NOT apply it to anything;
  // the caller decides which object receives the returned value.
  glm::vec3 calculatePhysics(const glm::vec3 & currentVelocity, float fixedDt);

  // Returns true if a collision occurred this step. Stub until a collision system exists.
  bool detectCollision(Context & ctx);
}

#endif