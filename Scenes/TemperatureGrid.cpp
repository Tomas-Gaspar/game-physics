#include "TemperatureGrid.h"
#include <iostream>

TemperatureGrid::TemperatureGrid(int m, int n, 
    std::vector<std::vector<float>> initialTemperatures, 
    float diffusionCoefficient
) : diffusionCoefficient(diffusionCoefficient)
{
    temperatures = initialTemperatures;
    dx = m / (temperatures.size() - 1.0f);
    dy = n / (temperatures[0].size() - 1.0f);
}

void TemperatureGrid::applyDirichletBoundary(std::vector<std::vector<float>>& grid, float boundaryValue)
{
    std::vector<float> row(grid[0].size(), boundaryValue);
    grid.insert(grid.begin(), row);
    grid.push_back(row);

    for (size_t i = 0; i < grid.size(); i++)
    {
        grid[i].insert(grid[i].begin(), boundaryValue);
        grid[i].push_back(boundaryValue);
    }
}

void TemperatureGrid::explicitEulerStep(float deltaTime)
{
    std::vector<std::vector<float>> newTemperatures = temperatures;

    for (size_t i = 1; i < temperatures.size() - 1; i++)
    {
        for (size_t j = 1; j < temperatures[i].size() - 1; j++)
        {
            newTemperatures[i][j] = temperatures[i][j] + diffusionCoefficient * deltaTime * (
                (temperatures[i + 1][j] - 2 * temperatures[i][j] + temperatures[i - 1][j]) / (dx * dx) +
                (temperatures[i][j + 1] - 2 * temperatures[i][j] + temperatures[i][j - 1]) / (dy * dy)
            );
        }
    }

    temperatures = newTemperatures;
}

float TemperatureGrid::getTemperature(int i, int j) const
{
    return temperatures[i + 1][j + 1];
}

std::vector<float> TemperatureGrid::getImage() const
{
    std::vector<float> image;
    for (size_t i = 1; i < temperatures.size() - 1; i++)
    {
        for (size_t j = 1; j < temperatures[i].size() - 1; j++)
        {
            image.push_back(temperatures[i][j]);
        }
    }
    return image;
}

int TemperatureGrid::getWidth() const
{
    return temperatures.size() - 2;
}

int TemperatureGrid::getHeight() const
{
    return temperatures[0].size() - 2;
}

void TemperatureGrid::setDiffusionCoefficient(float diffusionCoefficient)
{
    this->diffusionCoefficient = diffusionCoefficient;
}