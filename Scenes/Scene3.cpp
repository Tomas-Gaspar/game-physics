#include "Scene3.h"
#include "Inertia.h"
#include "src/util/CollisionDetection.h"
#include <imgui.h>

void Scene3::init()
{
    bodyA = RigidBody(glm::vec3(0, -1, 0), glm::vec3(0, glm::radians(20.0f), glm::radians(45.0f)), glm::vec3(1, 0.6, 0.5), glm::vec3(0, 0.5f, 0),
                      glm::vec3(0), 2.0f, Inertia::getInertiaTensor(Inertia::SOLID_CUBOID, 2.0f, glm::vec3(1, 0.6, 0.5)));

    bodyB = RigidBody(glm::vec3(0, 1, 0), glm::vec3(0), glm::vec3(1, 0.6, 0.5), glm::vec3(0),
                      glm::vec3(0), 2.0f, Inertia::getInertiaTensor(Inertia::SOLID_CUBOID, 2.0f, glm::vec3(1, 0.6, 0.5)));
    
}

void Scene3::simulateStep()
{
    bodyA.integrate(timestep);
    bodyB.integrate(timestep);

    glm::mat4 worldA = bodyA.getWorldMatrix();
    glm::mat4 worldB = bodyB.getWorldMatrix();
    CollisionInfo info = collisionTools::checkCollisionSAT(worldA, worldB);

    if (info.isColliding) {
        glm::vec3 collisionToA = bodyA.getPosition() - info.collisionPointWorld;

        if (glm::dot(collisionToA, info.normalWorld) > 0) 
            bodyA.collideWith(bodyB, info);
        else 
            bodyB.collideWith(bodyA, info);
    }
}

void Scene3::onDraw(Renderer &renderer)
{
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));

    renderer.drawCube(bodyA.getPosition(), bodyA.getRotation(), bodyA.getScale(), glm::vec4(1));
    renderer.drawCube(bodyB.getPosition(), bodyB.getRotation(), bodyB.getScale(), glm::vec4(1));
}

void Scene3::onGUI()
{
    ImGui::SliderFloat("Timestep", &timestep, 0.001f, 0.1f);
}