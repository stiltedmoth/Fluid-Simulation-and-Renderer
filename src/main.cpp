#include <iostream>
#include "renderer/VulkanRenderer.h"

int main()
{
    VulkanRenderer* renderer = new VulkanRenderer();

    while (renderer->isRunning())
    {
        renderer->update();
        renderer->render();
    }

    return 0;
}