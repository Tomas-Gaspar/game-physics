#pragma once
#include <vector>

class TemperatureGrid
{
private:
    float diffusionCoefficient;
    float dx;
    float dy;

    std::vector<std::vector<float>> temperatures;
public:
    TemperatureGrid(int width, int height, 
        std::vector<std::vector<float>> initialTemperatures, 
        float diffusionCoefficient = 0.1f
    );

    static void applyDirichletBoundary(std::vector<std::vector<float>>& grid, float boundaryValue = 0.0f);

    void explicitEulerStep(float deltaTime);
    void implicitEulerStep(float deltaTime);

    float getTemperature(int i, int j) const;
    std::vector<float> getImage() const;
    int getWidth() const;
    int getHeight() const;

    void setDiffusionCoefficient(float diffusionCoefficient);
    void setTemperature(int i, int j, float value);
};
