#include "TemperatureGrid.h"
#include "util/pcgsolver.h"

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

void TemperatureGrid::implicitEulerStep(float deltaTime)
{
    SparseMatrix<float> A((temperatures.size() - 2) * (temperatures[0].size() - 2));
    std::vector<float> b;
    
    float lambdaX = diffusionCoefficient * deltaTime / (dx * dx);
    float lambdaY = diffusionCoefficient * deltaTime / (dy * dy);

    for (size_t i = 1; i < temperatures.size() - 1; i++)
    {
        for (size_t j = 1; j < temperatures[i].size() - 1; j++)
        {
            size_t row = temperatures[i].size() - 2;
            size_t idx = (i - 1) * (temperatures[i].size() - 2) + (j - 1);

            A.set_element(idx, idx, 1 + 2 * lambdaX + 2 * lambdaY);

            if (i > 1)
                A.set_element(idx, idx - row, -lambdaX);
            if (i < temperatures.size() - 2)
                A.set_element(idx, idx + row, -lambdaX);
            if (j > 1) 
                A.set_element(idx, idx - 1, -lambdaY);
            if (j < row)
                A.set_element(idx, idx + 1, -lambdaY);

            b.push_back(temperatures[i][j]);
        }
    }

    std::vector<float> x(b.size(), 0.0f);
    SparsePCGSolver<float> solver;
    float residual;
    int iterations;
    solver.solve(A, b, x, residual, iterations);

    for (size_t i = 1; i < temperatures.size() - 1; i++)
    {
        for (size_t j = 1; j < temperatures[i].size() - 1; j++)
        {
            int row = (i - 1) * (temperatures[i].size() - 2) + (j - 1);
            temperatures[i][j] = x[row];
        }
    }   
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

void TemperatureGrid::setTemperature(int i, int j, float value)
{
    temperatures[i + 1][j + 1] = value;
}