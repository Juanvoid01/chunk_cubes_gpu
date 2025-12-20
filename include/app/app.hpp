#pragma once

#include <SDL3/SDL.h>
#include <memory>
#include "renderer.hpp"

class App
{
public:
    App() = delete;
    App(const char* title);

    inline void render() { renderer->render();}

private:

    std::unique_ptr<Renderer> renderer;

};