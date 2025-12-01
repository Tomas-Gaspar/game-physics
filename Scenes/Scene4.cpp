#include "Scene4.h"
#include "Inertia.h"
#include "src/util/CollisionDetection.h"
#include <imgui.h>

void Scene4::init()
{
    bodies = {
        RigidBody(glm::vec3(0, -1, 0), glm::vec3(0, glm::radians(20.0f), glm::radians(45.0f)), glm::vec3(1, 0.6, 0.5), glm::vec3(0, 0.5f, 0),
                  glm::vec3(0), 1.0f, Inertia::getInertiaTensor(Inertia::SOLID_CUBOID, 1.0f, glm::vec3(1, 0.6, 0.5))),
        RigidBody(glm::vec3(0, 1, 0), glm::vec3(0), glm::vec3(1, 0.6, 0.5), glm::vec3(0),
                  glm::vec3(0), 1.0f, Inertia::getInertiaTensor(Inertia::SOLID_CUBOID, 1.0f, glm::vec3(1, 0.6, 0.5))),
        RigidBody(glm::vec3(0, 0, 1), glm::vec3(0, glm::radians(10.0f), glm::radians(15.0f)), glm::vec3(0.5, 0.5, 0.5), glm::vec3(0),
                  glm::vec3(0), 1.0f, Inertia::getInertiaTensor(Inertia::SOLID_CUBOID, 1.0f, glm::vec3(0.5, 0.5, 0.5))),
        RigidBody(glm::vec3(0, 0, -1), glm::vec3(glm::radians(45.0f), glm::radians(20.0f), glm::radians(45.0f)), glm::vec3(0.5, 0.5, 0.5), glm::vec3(0),
                  glm::vec3(0), 1.0f, Inertia::getInertiaTensor(Inertia::SOLID_CUBOID, 1.0f, glm::vec3(0.5, 0.5, 0.5))),
    };

    glm::mat4 scale = glm::scale(glm::mat4(1), glm::vec3(5));
    walls = {
        glm::translate(glm::mat4(1), glm::vec3(0, -5, 0)) * scale,
        glm::translate(glm::mat4(1), glm::vec3(0, 5, 0)) * scale,
        glm::translate(glm::mat4(1), glm::vec3(5, 0, 0)) * scale,
        glm::translate(glm::mat4(1), glm::vec3(-5, 0, 0)) * scale,
        glm::translate(glm::mat4(1), glm::vec3(0, 0, -5)) * scale,
        glm::translate(glm::mat4(1), glm::vec3(0, 0, 5)) * scale,
    };
}

void Scene4::simulateStep()
{
    for (RigidBody &body : bodies) {
        body.integrate(timestep);
        body.clearForces();
        body.applyForce({glm::vec3(0, 0, -9.81f * body.getMass()), body.getPosition()});
    }

    for (size_t i = 0; i < bodies.size(); i++)
    {
        RigidBody &bodyA = bodies[i];
        glm::mat4 worldA = bodyA.getWorldMatrix();

        for (size_t j = i + 1; j < bodies.size(); j++)
        {
            RigidBody &bodyB = bodies[j];
            glm::mat4 worldB = bodyB.getWorldMatrix();
            CollisionInfo info = collisionTools::checkCollisionSAT(worldA, worldB);

            if (info.isColliding)
            {
                glm::vec3 collisionToA = bodyA.getPosition() - info.collisionPointWorld;

                if (glm::dot(collisionToA, info.normalWorld) > 0)
                    bodyA.collideWith(bodyB, info);
                else
                    bodyB.collideWith(bodyA, info);
            }
        }

        for (glm::mat4 wall : walls)
        {
            CollisionInfo info = collisionTools::checkCollisionSAT(worldA, wall);
            glm::vec3 wallTranslation = glm::vec3(wall[3]);
            info.normalWorld = glm::normalize(-wallTranslation);
            
            if (info.isColliding) {
                bodyA.collideWithStatic(info);
                bodyA.setPosition(bodyA.getPosition() + info.normalWorld * info.depth);
            }
        }
    }
}

    void Scene4::onDraw(Renderer & renderer)
    {
        static const glm::vec3 colors[] = {
            glm::vec3(1, 0, 0),
            glm::vec3(0, 1, 0),
            glm::vec3(0, 0, 1),
            glm::vec3(1, 1, 0),
        };
        renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));

        for (int i = 0; i < bodies.size(); i++)
        {
            if (selectedObject == i + 1)
                renderer.drawCube(bodies[i].getPosition(), bodies[i].getRotation(), bodies[i].getScale(), glm::vec4(1, 1, 1, 1));
            else
                renderer.drawCube(bodies[i].getPosition(), bodies[i].getRotation(), bodies[i].getScale(), glm::vec4(colors[i], 1));
        }

        camMatrix = renderer.camera.viewMatrix;
    }

    void Scene4::onGUI()
    {
        ImGui::SliderFloat("Timestep", &timestep, 0.001f, 0.1f);

        ImGui::Combo("Point", &selectedObject, " \0 1\0 2\0 3\0 4\0");
        if (selectedObject > 0)
        {
            RigidBody &body = bodies[selectedObject - 1];
            if (ImGui::IsMouseDown(ImGuiMouseButton_Right))
            {
                auto drag = ImGui::GetMouseDragDelta(1);
                if (!(drag.x == 0 && drag.y == 0))
                {
                    auto dx = drag.x * glm::vec3(inverse(camMatrix) * glm::vec4(1, 0, 0, 0));
                    auto dy = -drag.y * glm::vec3(inverse(camMatrix) * glm::vec4(0, 1, 0, 0));

                    body.applyForce({(dx + dy), body.getPosition() + glm::vec3(0.3, 0.5, 0.25)});
                }

                ImGui::ResetMouseDragDelta(1);
            }

            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("Right click and drag to apply a force to the selected point.");
            ImGui::PopStyleColor();
        }
    }