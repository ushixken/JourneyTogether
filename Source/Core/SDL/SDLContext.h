#ifndef SDLCONTEXT_H
#define SDLCONTEXT_H

class SDLContext {
  private:
    bool m_hasInit{false};

  public:
    bool init();
    ~SDLContext();
};

#endif
