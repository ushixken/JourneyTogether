#include "SDLContext.h"
#include <SDL3/SDL.h>
#include <iostream>

bool SDLContext::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Failed to initialize video: " << SDL_GetError() << '\n';
        return false;
    }
    m_hasInit = true;
    return true;
}

SDLContext::~SDLContext() {
    if (m_hasInit) {
        SDL_Quit();
        m_hasInit = false;
    }
    std::cout << "SDL Quit\n";
}
