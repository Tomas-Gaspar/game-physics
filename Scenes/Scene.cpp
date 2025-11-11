#include "Scene.h"
#include <imgui.h>

void Scene::onDraw(Renderer &renderer)
{
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));
}

void Scene::integrateMidpoint(std::vector<Point*>& points, std::vector<Spring*>& springs, float dt) {
    std::vector<Point> initial_points;

    for (Point* point : points) {
        initial_points.push_back(*point);
        point->clearForce();
    }

    for (Spring* s : springs) s->apply();
    
    for (Point* point : points) {
        point->integrateEuler(dt / 2.0f);
        point->clearForce();
    }

    for (Spring* s : springs) s->apply();
    
    for (size_t i = 0; i < points.size(); i++) {
        points[i]->setPosition(initial_points[i].getPosition() + points[i]->getVelocity() * dt);
        points[i]->setVelocity(initial_points[i].getVelocity() + points[i]->getAcceleration() * dt);
    }
}
