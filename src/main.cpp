#include <iostream>
#include "renderer/Renderer.h"
#include <chrono>

int main()
{
    Renderer* renderer = new Renderer();
    
    auto time = std::chrono::high_resolution_clock::now();
    while (renderer->isRunning())
    {
        float delta = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - time).count() / 1000000.f;
        time = std::chrono::high_resolution_clock::now();
        renderer->update(delta);
        renderer->render();
    }

    return 0;
}