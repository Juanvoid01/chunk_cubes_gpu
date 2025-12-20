#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>
#include <SDL3/SDL.h>
#include <cstdio>

#include "app.hpp"


SDL_AppResult SDL_AppInit(void** appstate, [[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return SDL_APP_FAILURE;
    }

    try {
        App* app = new App("chunk cubes gpu");
        *appstate = app;

    } catch(const std::exception& e)
    {
        printf("Application initialization failed: %s", e.what());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE; 
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {

    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    
    App* app = (App*)appstate;

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
    App* app = (App*)appstate;

    app->render();

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {

    if (result == SDL_APP_FAILURE) {
        SDL_Log("Application shutting down due to failure.");
    }

    if (appstate) {
        App* app = (App*)appstate;
        delete app;
    }
    SDL_Quit();
}