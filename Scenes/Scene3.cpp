#include "Scene3.h"
#include <imgui.h>

void Scene3::init()
{
    std::vector<std::vector<float>> initialTemperatures(16, std::vector<float>(16, 0.0f));
    for (int i = 0; i < 16; ++i)
    {
        for (int j = 0; j < 16; ++j)
        {
            initialTemperatures[i][j] = static_cast<float>(rand()) / RAND_MAX * 10.0f;
        }
    }
    TemperatureGrid::applyDirichletBoundary(initialTemperatures, 0.0f);

    grid = TemperatureGrid(1, 1, initialTemperatures, diffusionCoefficient);
}

void Scene3::simulateStep()
{
    if (pause) return;
    grid.implicitEulerStep(timestep);
}

void Scene3::onDraw(Renderer &renderer)
{
    renderer.drawImage(
        grid.getImage(),
        grid.getWidth(),
        grid.getHeight()
    );
}

void Scene3::onGUI()
{
    ImGui::SliderFloat("Timestep", &timestep, 0.001f, 0.1f);
    if (ImGui::SliderFloat("Diffusion Coefficient", &diffusionCoefficient, 0.01f, 1.0f)) {
        grid.setDiffusionCoefficient(diffusionCoefficient);
    }
    ImGui::Checkbox("Pause", &pause);
    if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_Space)) {
        pause = !pause;
    }
}