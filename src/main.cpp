#include <iostream>
#include "renderer/Renderer.h"

int main()
{
    Renderer* renderer = new Renderer();
    
    while (renderer->isRunning())
    {
        renderer->update();
        renderer->render();
    }

    return 0;
}