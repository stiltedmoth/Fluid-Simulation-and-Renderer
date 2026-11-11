#include <iostream>
#include "renderer/VulkanRenderer.h"

int main()
{
    VulkanRenderer* renderer = new VulkanRenderer();

    bool running = true;
    while (running)
    {
        if (!renderer->pollWindow()) {
            running = false;
        }
        
        renderer->render();
    }

    return 0;
}