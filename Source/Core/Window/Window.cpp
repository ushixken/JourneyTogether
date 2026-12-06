#include "Window.h"
#include <iostream>

Window::Window(int width, int height, std::string_view title) : m_width{width}, m_height{height}, m_title{title} {
}

bool Window::createWindow() {
    m_window = SDL_CreateWindow(m_title.c_str(), m_width, m_height, SDL_WINDOW_VULKAN);
    if (!m_window) {
        std::cerr << "Failed to create window: " << SDL_GetError() << '\n';
        return false;
    }
    if (!getExtensions()) {
        return false;
    }
    return true;
}

SDL_Window* Window::getWindow() const {
    return m_window;
}

bool Window::getExtensions() {
    extension_names = SDL_Vulkan_GetInstanceExtensions(&extension_count);
    if (!extension_names) {
        return false;
    }
    return true;
}

uint32_t Window::getExtensionCount() const {
    return extension_count;
}
const char* const* Window::getExtensionNames() const {
    return extension_names;
}

void Window::destroy() {
    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }
}

Window::~Window() {
    destroy();
    std::cout << "window destroyed\n";
}
