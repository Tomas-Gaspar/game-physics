#include "Scene4.h"
#include <imgui.h>

void Scene4::init()
{
    std::vector<std::vector<float>> initialTemperatures(
        resolution.first, std::vector<float>(resolution.second, 0.0f));
    for (int i = 0; i < resolution.first; ++i)
    {
        for (int j = 0; j < resolution.second; ++j)
        {
            initialTemperatures[i][j] = static_cast<float>(rand()) / RAND_MAX;
        }
    }
    TemperatureGrid::applyDirichletBoundary(initialTemperatures, 0.0f);

    grid = TemperatureGrid(domain.first, domain.second, initialTemperatures, diffusionCoefficient);
}

void Scene4::simulateStep()
{
    if (pause) return;

    if (useImplicitEuler) grid.implicitEulerStep(timestep);
    else grid.explicitEulerStep(timestep);
}

void Scene4::onDraw(Renderer &renderer)
{
    renderer.drawImage(
        grid.getImage(),
        grid.getWidth(),
        grid.getHeight()
    );
}

void Scene4::onGUI()
{
    ImGui::Combo("Integration Method", &useImplicitEuler, "Explicit Euler\0Implicit Euler\0");

    ImGui::SliderFloat("Timestep", &timestep, 0.001f, 0.1f);
    if (ImGui::SliderFloat("Diffusion Coefficient", &diffusionCoefficient, 0.01f, 1.0f)) {
        grid.setDiffusionCoefficient(diffusionCoefficient);
    }

    bool newGrid = false;
    newGrid |= ImGui::DragInt2("Resolution", &resolution.first, 1, 4, 128);
    newGrid |= ImGui::DragInt2("Domain", &domain.first, 1, 1, 10);

    ImGui::SliderFloat("Click Temperature", &tempClickValue, 0.0f, 100.0f);
    if (ImGui::IsMouseDown(ImGuiMouseButton_Left) && !ImGui::GetIO().WantCaptureMouse) {
        ImVec2 mousePos = ImGui::GetMousePos();
        ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        
        int gridX = mousePos.x / displaySize.x * resolution.first;
        int gridY = mousePos.y / displaySize.y * resolution.second;

        grid.setTemperature(gridY, gridX, tempClickValue / 100.0f);
    }

    ImGui::Checkbox("Pause", &pause);
    if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_Space)) {
        pause = !pause;
    }

    if (newGrid) {
        pause = true;
        init();
    }
}