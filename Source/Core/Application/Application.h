#ifndef APPLICATION_H
#define APPLICATION_H

#include "Core/Window/Window.h"
#include "Core/SDL/SDLContext.h"
#include "Core/Graphics/Vulkan/VulkanContext.h"
#include "Core/Graphics/Vulkan/Swapchain.h"

class Application {
  private:
    bool m_isRunning{false};
    SDLContext m_sdl;
    Window m_window;
    VulkanContext m_vulkan;
    Swapchain m_swapchain;

  public:
    Application();
    bool initApp();
    void update(double deltaTime);
    void runApp();
};

#endif
