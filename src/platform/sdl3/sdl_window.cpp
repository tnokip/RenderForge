#include "sdl_window.hpp"
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>

namespace rf 
{

SDLWindow::SDLWindow()
{
    SDL_Init(SDL_INIT_VIDEO);
}

SDLWindow::~SDLWindow()
{
    SDL_DestroyWindow(m_window);
    SDL_Quit();
}

bool SDLWindow::create(int width, int height, const char* title)
{
    m_window = SDL_CreateWindow(title, width, height, 0);
    return m_window != nullptr;
}

void SDLWindow::pollEvents()
{
    m_input = InputState{};

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch(event.type)
        {
            case SDL_EVENT_QUIT:
                m_shouldClose = true;
                break;

            case SDL_EVENT_MOUSE_MOTION:
                if(event.motion.state & SDL_BUTTON_LMASK)
                {
                    m_input.dx += event.motion.xrel;
                    m_input.dy += event.motion.yrel;
                }
                break;

            case SDL_EVENT_MOUSE_WHEEL:
                m_input.wheel += event.wheel.y;
                break;

            case SDL_EVENT_KEY_DOWN:
                if(event.key.repeat) break;
                if(event.key.key == SDLK_W) m_input.toggleWire = true;
                if(event.key.key == SDLK_ESCAPE) m_shouldClose = true;
                break;
        }
    }
}

bool SDLWindow::shouldClose() const
{
    return m_shouldClose;
}


const InputState & SDLWindow::input() const
{
    return m_input;
}

void* SDLWindow::nativeHandle()
{
    return m_window;
}

}
