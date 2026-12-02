#include "FluidSim.h"

#include <iostream>

FluidSim::FluidSim()
{
    initialise();
    printGrid();

    for (int i = 0; i < 16; ++i)
    {
        calculatePressure(1.f / 60.f);
        updateVelocity(1.f / 60.f);
    }
}

void FluidSim::update(float delta)
{
    if (delta <= 0.f) { std::cout << "skip\n"; return; }

    calculatePressure(delta);
    updateVelocity(delta);
    //advectVelocity(delta);

    updateParticles(delta);
}

void FluidSim::printGrid()
{
    std::cout << "\n\n ----- STEP ----- \n\n";

    std::cout << "Velocity View\n\n";

    for (int y = gridHeight; y >= 0; --y)
    {
        for (int x = 0; x < gridWidth; ++x)
        {
            std::string vel = std::to_string(cellVelocitiesY[x][y]);
            vel = vel.substr(0, 4);
            std::cout << "|-- " << vel << " --";
        }
        std::cout << "|\n";
        if (y == 0) { continue; }
        for (int x = 0; x < gridWidth + 1; ++x)
        {
            std::string vel = std::to_string(cellVelocitiesX[x][y - 1]);
            vel = vel.substr(0, 4);
            std::cout << vel << "       ";
        }
        std::cout << "\n";
    }
    std::cout << "\n\n";

    std::cout << "Divergence View\n\n";
    for (int y = gridHeight - 1; y >= 0; --y)
    {
        for (int x = 0; x < gridWidth; ++x)
        {
            std::cout << "_______";
        }
        std::cout << "_\n";
        for (int x = 0; x < gridWidth; ++x)
        {
            std::string divergence = std::to_string(calculateCellDivergence(x, y));
            divergence = divergence.substr(0, 4);

            std::cout << "| " << divergence << " ";
        }
        std::cout << "|\n";
    }
    for (int x = 0; x < gridWidth; ++x)
    {
        std::cout << "_______";
    }
    std::cout << "_\n";
}

void FluidSim::applyForce()
{
    cellVelocitiesX[1][1] = 10.f;
}

const std::vector<FluidSim::Particle>& FluidSim::getParticles()
{
    return particles;
}

void FluidSim::initialise()
{
    srand(time(0));
    //Initialise X velocities at cell boundaries
    for (int i = 0; i < gridWidth + 1; ++i)
    {
        cellVelocitiesX.push_back(std::vector<float>());
        tempVelocitiesX.push_back(std::vector<float>());

        for (int ii = 0; ii < gridHeight; ++ii)
        {
            cellVelocitiesX[i].push_back(((float) rand() / RAND_MAX) - 0.5f);
            tempVelocitiesX[i].push_back(0.f);
        }
    }

    //Initialise Y velocities at cell boundaries
    for (int i = 0; i < gridWidth; ++i)
    {
        cellVelocitiesY.push_back(std::vector<float>());
        tempVelocitiesY.push_back(std::vector<float>());

        for (int ii = 0; ii < gridHeight + 1; ++ii)
        {
            cellVelocitiesY[i].push_back(((float) rand() / RAND_MAX) - 0.5f);
            tempVelocitiesY[i].push_back(0.f);
        }
    }

    //Initialise cell pressures
    for (int i = 0; i < gridWidth; ++i)
    {
        cellPressures.push_back(std::vector<float>());

        for (int ii = 0; ii < gridHeight; ++ii)
        {
            cellPressures[i].push_back(0.0f);
        }
    }

    //Initialise solid cells
    for (int i = 0; i < gridWidth; ++i)
    {
        cellSolid.push_back(std::vector<bool>());

        for (int ii = 0; ii < gridHeight; ++ii)
        {
            cellSolid[i].push_back(i == 0 || i == (gridWidth - 1) || ii == 0 || (ii == gridHeight - 1));
        }
    }

    //Set velocity at solid boundaries
    for (int x = 0; x < gridWidth; ++x)
    {
        for (int y = 0; y < gridHeight; ++y)
        {
            if (cellSolid[x][y])
            {
                cellVelocitiesX[x][y] = 0.f;
                cellVelocitiesX[x + 1][y] = 0.f;
                cellVelocitiesY[x][y] = 0.f;
                cellVelocitiesY[x][y + 1] = 0.f;
            }
        }
    }

    //Create Particles
    for (float x = 1; x < gridWidth - 1.f; x += 0.5f)
    {
        for (float y = 1; y < gridHeight - 1.f; y += 0.5f)
        {
            particles.push_back(Particle(glm::vec3(x, y, 0.f)));
        }
    }
}

float FluidSim::calculateCellDivergence(int x, int y)
{
    float top = cellVelocitiesY[x][y + 1];
    float bottom = cellVelocitiesY[x][y];
    float left = cellVelocitiesX[x][y];
    float right = cellVelocitiesX[x + 1][y];

    float gradientX = right - left;
    float gradientY = top - bottom;
    float divergence = gradientX + gradientY;

    return divergence;
}

void FluidSim::advectVelocity(float delta)
{
    //TODO: Investigate Runge-Kutta method

    //Advect x component
    for (int x = 0; x <= gridWidth; ++x)
    {
        for (int y = 0; y < gridHeight; ++y)
        {
            if (isCellSolid(x - 1, y) || isCellSolid(x, y)) 
            {
                tempVelocitiesX[x][y] = cellVelocitiesX[x][y];
                continue;
            }

            float prevX = (float) x - (cellVelocitiesX[x][y] * delta);
            float prevY = (float) y - (getInterpolatedVelocityY(prevX, y) * delta);
            float prevVel = getInterpolatedVelocityX(prevX, prevY);
            tempVelocitiesX[x][y] = prevVel;
        }
    }

    //Advect y component
    for (int x = 0; x < gridWidth; ++x)
    {
        for (int y = 0; y <= gridHeight; ++y)
        {
            if (isCellSolid(x, y - 1) || isCellSolid(x, y)) 
            {
                tempVelocitiesY[x][y] = cellVelocitiesY[x][y];
                continue; 
            }

            float prevY = (float) y - (cellVelocitiesY[x][y] * delta);
            float prevX = (float) x - (getInterpolatedVelocityX(x, prevY) * delta);
            float prevVel = getInterpolatedVelocityY(prevX, prevY);
            tempVelocitiesY[x][y] = prevVel;
        }
    }
    
    //Update from temp
    for (int x = 0; x <= gridWidth; ++x)
    {
        for (int y = 0; y < gridHeight; ++y)
        {
            cellVelocitiesX[x][y] = tempVelocitiesX[x][y];
        }
    }

    for (int x = 0; x < gridWidth; ++x)
    {
        for (int y = 0; y <= gridHeight; ++y)
        {
            cellVelocitiesY[x][y] = tempVelocitiesY[x][y];
        }
    }
}

void FluidSim::calculatePressure(float delta)
{
    //TODO: Investigate MICCG(0)

    //Gauss-Seidel Iteration
    for (int iterations = 0; iterations < 32; ++iterations)
    {
        for (int x = 0; x < gridWidth; ++x)
        {
            for (int y = 0; y < gridHeight; ++y)
            {
                calculatePressureAtCell(x, y, delta);
            }
        }
    }
}

void FluidSim::calculatePressureAtCell(int x, int y, float delta)
{
    if (isCellSolid(x, y))
    {
        cellPressures[x][y] = 0.f;
        return;
    }

    float nonSolidNeighbours = !isCellSolid(x - 1, y) + !isCellSolid(x + 1, y) + !isCellSolid(x, y - 1) + !isCellSolid(x, y + 1);
    if (nonSolidNeighbours == 0)
    {
        cellPressures[x][y] = 0;
        return;
    }

    float neighbourPressure = getPressure(x - 1, y) + getPressure(x + 1, y) + getPressure(x, y - 1) + getPressure(x, y + 1);
    float deltaVel = (cellVelocitiesX[x + 1][y] - cellVelocitiesX[x][y]) + (cellVelocitiesY[x][y + 1] - cellVelocitiesY[x][y]);
    float newPressure = (neighbourPressure - (deltaVel / delta)) / nonSolidNeighbours;

    cellPressures[x][y] = newPressure;
}

void FluidSim::updateVelocity(float delta)
{
    const float k = delta / (density * cellSize);

    for (int x = 0; x < gridWidth + 1; ++x)
    {
        for (int y = 0; y < gridHeight; ++y)
        {
            if (isCellSolid(x, y) || isCellSolid(x - 1, y)) { continue; }
            
            cellVelocitiesX[x][y] -= k * (getPressure(x, y) - getPressure(x - 1, y));
        }    
    }

    for (int x = 0; x < gridWidth; ++x)
    {
        for (int y = 0; y < gridHeight + 1; ++y)
        {
            if (isCellSolid(x, y) || isCellSolid(x, y - 1)) { continue; }

            cellVelocitiesY[x][y] -= k * (getPressure(x, y) - getPressure(x, y - 1));
        }    
    }

    for (int x = 0; x < gridWidth; ++x)
    {
        for (int y = 0; y < gridHeight; ++y)
        {
            if (cellSolid[x][y])
            {
                cellVelocitiesX[x][y] = 0.f;
                cellVelocitiesX[x + 1][y] = 0.f;
                cellVelocitiesY[x][y] = 0.f;
                cellVelocitiesY[x][y + 1] = 0.f;
            }
        }
    }
}

bool FluidSim::isCellSolid(float x, float y)
{
    if (x < 0 || x >= gridWidth || y < 0 || y >= gridHeight) { return true; }
    return cellSolid[x][y];
}

float FluidSim::getCellVelocityX(int x, int y)
{
    if (x < 0 || x > gridWidth || y < 0 || y >= gridHeight) { return 0; }
    return cellVelocitiesX[x][y];
}

float FluidSim::getCellVelocityY(int x, int y)
{
    if (x < 0 || x >= gridWidth || y < 0 || y > gridHeight) { return 0; }
    return cellVelocitiesY[x][y];
}

float FluidSim::getInterpolatedVelocityX(float x, float y)
{
    int intX = (int)x;
    int intY = (int)y;
    float fracX = x - intX;
    float fracY = y - intY;

    bool upperHalf = fracY > 0.5f;
    if (upperHalf) { intY += 1; fracY -= 0.5f; }
    else { fracY += 0.5f; }
    
    float tl = getCellVelocityX(intX, intY);
    float tr = getCellVelocityX(intX + 1, intY);
    float bl = getCellVelocityX(intX, intY - 1);
    float br = getCellVelocityX(intX + 1, intY - 1);

    float leftVel = (tl * fracY) + (bl * (1 - fracY));
    float rightVel = (tr * fracY) + (br * (1 - fracY));
    float finalVel = (rightVel * fracX) + (leftVel * (1 - fracX));

    return finalVel;
}

float FluidSim::getInterpolatedVelocityY(float x, float y)
{
    int intX = (int)x;
    int intY = (int)y;
    float fracX = x - intX;
    float fracY = y - intY;

    bool rightHalf = fracY > 0.5f;
    if (rightHalf) { intX += 1; fracX -= 0.5f; }
    else { fracX += 0.5f; }

    float tl = getCellVelocityY(intX - 1, intY + 1);
    float tr = getCellVelocityY(intX, intY + 1);
    float bl = getCellVelocityY(intX - 1, intY);
    float br = getCellVelocityY(intX, intY);

    float leftVel = (tl * fracY) + (bl * (1 - fracY));
    float rightVel = (tr * fracY) + (br * (1 - fracY));
    float finalVel = (rightVel * fracX) + (leftVel * (1 - fracX));

    return finalVel;
}

void FluidSim::updateParticles(float delta)
{
    for (Particle& particle : particles)
    {
        if (isCellSolid((int)particle.position.x, (int)particle.position.y)) { continue; }
        float xv = getInterpolatedVelocityX(particle.position.x, particle.position.y);
        float yv = getInterpolatedVelocityY(particle.position.x, particle.position.y);
        particle.position.x += xv * delta;
        if (isCellSolid((int) particle.position.x, (int) particle.position.y)) { particle.position.x -= xv * delta; }
        particle.position.y += yv * delta;
        if (isCellSolid((int) particle.position.x, (int) particle.position.y)) { particle.position.y -= xv * delta; }
    }
}

float FluidSim::getPressure(int x, int y)
{
    if (isCellSolid(x, y)) { return 0.f; }
    return cellPressures[x][y];
}
