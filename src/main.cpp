#include <iostream>
#include <chrono>
#include "renderer/Renderer.h"
#include "simulation/FluidSim.h"

int main()
{
    Renderer* renderer = new Renderer();
    FluidSim* fluidSim = new FluidSim();

    bool p = false;

    int i = 0;

    auto time = std::chrono::high_resolution_clock::now();
    while (renderer->isRunning())
    {
        float delta = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - time).count() / 1000000.f;
        time = std::chrono::high_resolution_clock::now();

        if (glfwGetKey(renderer->getWindow(), GLFW_KEY_SPACE))
        {
            if (!p) {
            //    fluidSim->applyForce();
                fluidSim->printGrid(); 
            }
            p = true;
        }
        else if (glfwGetKey(renderer->getWindow(), GLFW_KEY_ENTER))
        {
            if (!p) {
                fluidSim->applyForce();
                //fluidSim->printGrid(); 
            }
            p = true;
        }
        else { p = false; }


        fluidSim->update(delta);
        renderer->update(delta);
        renderer->setInstanceData((std::vector<InstanceData>&)fluidSim->getParticles());
        
        renderer->render();

        //fluidSim->printGrid();
        //if (++i > 10) { return 0; }
    }

    return 0;
}