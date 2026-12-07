#ifndef WINDOW_H
#define WINDOW_H

#include <string>
#include <string_view>
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

class Window {
  private:
    int m_width;
    int m_height;
    std::string m_title;
    SDL_Window* m_window{nullptr};
    uint32_t extension_count{};
    const char* const* extension_names{};

  public:
    Window(int width, int height, std::string_view title);
    bool createWindow();
    SDL_Window* getWindow() const;
    uint32_t getExtensionCount() const;
    const char* const* getExtensionNames() const;
    bool getExtensions();

    void destroy();
    ~Window();
};

#endif
