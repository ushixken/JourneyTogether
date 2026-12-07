#include "Application.h"

#include <SDL3/SDL.h>
#include <iostream>

Application::Application() : m_window{1280, 720, "Doom Engine"}, m_swapchain(m_window, m_vulkan), m_vulkan{m_window} {
}

bool Application::initApp() {
    if (!m_sdl.init())
        return false;
    if (!m_window.createWindow())
        return false;
    if (!m_vulkan.createInstance())
        return false;
    if (!m_vulkan.createSurface())
        return false;
    if (!m_vulkan.selectPhysicalDevice())
        return false;
    if (!m_vulkan.makeDevice())
        return false;
    if (!m_swapchain.createSwapchain())
        return false;

    return true;
}

void Application::runApp() {
    m_isRunning = true;

    Uint64 prevCounter = SDL_GetPerformanceCounter();
    Uint64 performanceFrequency = SDL_GetPerformanceFrequency();

    while (m_isRunning) {
        Uint64 currCounter = SDL_GetPerformanceCounter();
        Uint64 elapsedTicks = currCounter - prevCounter;
        prevCounter = currCounter;
        double deltaTime = static_cast<double>(elapsedTicks) / performanceFrequency;
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                m_isRunning = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_ESCAPE) {
                    m_isRunning = false;
                }
            }
        }
        update(deltaTime);
    }
}

void Application::update(double deltaTime) {
}
