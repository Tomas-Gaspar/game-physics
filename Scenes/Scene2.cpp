#include "Scene2.h"

#include <imgui.h>
#include "Point.h"
#include "Spring.h"
#include <memory>


void Scene2::init()
{
    p0 = Point(glm::vec3(0, 0, 0), glm::vec3(-1, 0, 0), glm::vec3(0), 10.0f);
    p1 = Point(glm::vec3(0, 2, 0), glm::vec3(1, 0, 0), glm::vec3(0), 10.0f);

    spring = std::make_unique<Spring>(&p0, &p1, 40.0f, 1.0f);
}

void Scene2::simulateStep()
{
    p0.clearForce();
    p1.clearForce();

    spring->apply();

    p0.integrateEuler(timestep);
    p1.integrateEuler(timestep);
}

void Scene2::onDraw(Renderer &renderer)
{
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));

    renderer.drawSphere(p0.getPosition(), 0.1f, glm::vec4(1, 0, 0, 1));
    renderer.drawSphere(p1.getPosition(), 0.1f, glm::vec4(0, 0, 1, 1));

    renderer.drawLine(p0.getPosition(), p1.getPosition(), glm::vec3(1, 1, 1));
}

void Scene2::onGUI()
{
    ImGui::SliderFloat("Timestep", &timestep, 0.001f, 0.02f);
}
