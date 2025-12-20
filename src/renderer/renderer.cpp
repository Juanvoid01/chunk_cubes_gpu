#include "renderer.hpp"
#include <stdexcept>

Renderer::Renderer(const char* title)
{
    const bool success = SDL_CreateWindowAndRenderer(title, 800, 600, 0, &window, &sdl_renderer);

    if(!success) {
        throw std::runtime_error("Renderer initialization failed: Could not create window and renderer");
    }

}

Renderer::~Renderer()
{
    SDL_DestroyRenderer(sdl_renderer);
    SDL_DestroyWindow(window);
}

void Renderer::render()
{
    SDL_Color background_color = { 33, 33, 33, 255 };

    clear_screen(background_color);

    SDL_FRect rect = { 350, 250, 100, 100 };
    SDL_SetRenderDrawColor(sdl_renderer, 0, 255, 127, 255);
    SDL_RenderFillRect(sdl_renderer, &rect); 

    present_screen();
}

void Renderer::clear_screen(SDL_Color bg_color)
{
    SDL_SetRenderDrawColor(sdl_renderer, bg_color.r, bg_color.g, bg_color.b, bg_color.a);
    SDL_RenderClear(sdl_renderer);   
}

void Renderer::present_screen()
{
    SDL_RenderPresent(sdl_renderer);
}

