#include "Scene2.h"
#include "Inertia.h"
#include <imgui.h>

void Scene2::init()
{
    body = RigidBody(glm::vec3(0), glm::vec3(0, 0, glm::radians(90.0f)), glm::vec3(1, 0.6, 0.5), glm::vec3(0),
                     glm::vec3(0), 2.0f, Inertia::getInertiaTensor(Inertia::SOLID_CUBOID, 2.0f, glm::vec3(1, 0.6, 0.5)));

    body.applyForce({glm::vec3(1, 1, 0), glm::vec3(0.3, 0.5, 0.25)});
    body.integrate(timestep);
    body.clearForces();
}

void Scene2::simulateStep()
{
    body.integrate(timestep);
}

void Scene2::onDraw(Renderer &renderer)
{
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));

    renderer.drawCube(body.getPosition(), body.getRotation(), body.getScale(), glm::vec4(1));

    camMatrix = renderer.camera.viewMatrix;
}

void Scene2::onGUI()
{
    ImGui::SliderFloat("Timestep", &timestep, 0.001f, 0.1f);

    if (ImGui::IsMouseDown(ImGuiMouseButton_Right))
    {
        auto drag = ImGui::GetMouseDragDelta(1);
        if (!(drag.x == 0 && drag.y == 0))
        {
            auto dx = drag.x * glm::vec3(inverse(camMatrix) * glm::vec4(1, 0, 0, 0));
            auto dy = -drag.y * glm::vec3(inverse(camMatrix) * glm::vec4(0, 1, 0, 0));

            body.applyForce({(dx + dy), body.getPosition() + glm::vec3(0.3, 0.5, 0.25)});
            body.integrate(timestep);
            body.clearForces();
        }

        ImGui::ResetMouseDragDelta(1);
    }
}