#include "Scene3.h"

#include <imgui.h>
#include "Point.h"
#include "Spring.h"
#include <memory>


void Scene3::init()
{
    p0 = Point(glm::vec3(0, 0, 0), glm::vec3(-1, 0, 0), glm::vec3(0), 10.0f);
    p1 = Point(glm::vec3(0, 2, 0), glm::vec3(1, 0, 0), glm::vec3(0), 10.0f);

    spring = std::make_unique<Spring>(&p0, &p1, 40.0f, 1.0f);
}

void Scene3::simulateStep()
{
    std::vector<Point*> pts = { &p0, &p1 };
    std::vector<Spring*> springs = { spring.get() };

    integrateMidpoint(pts, springs, timestep);
}

void Scene3::onDraw(Renderer &renderer)
{
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));

    renderer.drawSphere(p0.getPosition(), 0.1f, glm::vec4(1, 0, 0, 1));
    renderer.drawSphere(p1.getPosition(), 0.1f, glm::vec4(0, 0, 1, 1));

    renderer.drawLine(p0.getPosition(), p1.getPosition(), glm::vec3(1, 1, 1));
}

void Scene3::onGUI()
{
    ImGui::SliderFloat("Timestep", &timestep, 0.001f, 0.02f);
}
