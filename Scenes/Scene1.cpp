#include "Scene1.h"
#include "TemperatureGrid.h"
#include <iostream>

void Scene1::init()
{
    std::vector<std::vector<float>> initialTemperatures = {
        {6, 5, 1, -1, -2, -1},
        {4, 3, 0, -1, -3, -1},
        {3, 2, -1, -2, 4, -2}};
    TemperatureGrid::applyDirichletBoundary(initialTemperatures);

    TemperatureGrid grid = TemperatureGrid(2, 4, initialTemperatures);

    grid.explicitEulerStep(0.1f);

    std::cout << "Temperature at (1, 3) after one step: "
              << grid.getTemperature(1, 3) << std::endl
              << "Temperature at (0, 3) after one step: "
              << grid.getTemperature(0, 3) << std::endl
              << "Temperature at (0, 5) after one step: "
              << grid.getTemperature(0, 5) << std::endl;
}