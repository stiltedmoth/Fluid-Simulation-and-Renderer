#pragma once

#include "glm/glm.hpp"

//TODO: Grid resolution

class FluidSim
{
public:
struct Particle
{
    glm::vec3 position;
    float opacity = 1.f;
};

    FluidSim();
    void update(float delta);
    void printGrid();
    void applyForce();
    const std::vector<Particle>& getParticles();
private:
    void initialise();
    float calculateCellDivergence(int x, int y);
    void advectVelocity(float delta);
    void calculatePressure(float delta);
    void calculatePressureAtCell(int x, int y, float delta);
    void updateVelocity(float delta);
    bool isCellSolid(float x, float y);

    float getCellVelocityX(int x, int y);
    float getCellVelocityY(int x, int y);
    float getInterpolatedVelocityX(float x, float y);
    float getInterpolatedVelocityY(float x, float y);
    void updateParticles(float delta);

    const int gridHeight = 9;
    const int gridWidth = 16;
    const int density = 1;
    const float cellSize = 1;

    std::vector<Particle> particles;
    std::vector<std::vector<float>> cellVelocitiesX;
    std::vector<std::vector<float>> cellVelocitiesY;
    std::vector<std::vector<float>> tempVelocitiesX;
    std::vector<std::vector<float>> tempVelocitiesY;
    std::vector<std::vector<float>> cellPressures;
    std::vector<std::vector<bool>> cellSolid;
    float getPressure(int x, int y);
};