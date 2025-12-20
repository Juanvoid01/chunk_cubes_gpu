#pragma once

#include <SDL3/SDL.h>


class Renderer
{
public:

    Renderer() = delete;
    Renderer(const char* title);
    ~Renderer();

    void render();

private:

    SDL_Window* window;
    SDL_Renderer* sdl_renderer;

    void clear_screen(SDL_Color bg_color);
    void present_screen();

};