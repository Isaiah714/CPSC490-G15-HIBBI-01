#pragma once

#include "imgui.h"

#include "engine/include/ecs_core/entity_manager.hpp"
#include "engine/include/ecs_core/component_manager.hpp"
#include "engine/include/renderer/model_loader.hpp"

#include <SDL3/SDL.h>

namespace GuiInterface {
    void createInterface(SDL_Window * window, SDL_GLContext * glContext);
    void displayInterface(EntityManager       & manager,
                          ComponentManager    & components,
                          ModelLoader         & modelLoader,
                          std::vector<Entity> & entities);
    void destroyInterface();
    inline ImGuiIO* io = nullptr;
};