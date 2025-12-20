#include "app.hpp"


App::App(const char* title)
: renderer(std::make_unique<Renderer>(title))
{

}