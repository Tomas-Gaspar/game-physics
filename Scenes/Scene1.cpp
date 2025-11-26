#include "Scene1.h"
#include "RigidBody.h"
#include "Inertia.h"

#include <iostream>
#include <glm/gtx/string_cast.hpp>

void Scene1::init()
{
    RigidBody body(glm::vec3(0), glm::vec3(0, 0, glm::radians(90.0f)), glm::vec3(1, 0.6, 0.5), glm::vec3(0),
                   glm::vec3(0), 2.0f, Inertia::getInertiaTensor(Inertia::SOLID_CUBOID, 2.0f, glm::vec3(1, 0.6, 0.5)));

    body.applyForce({glm::vec3(1, 1, 0), glm::vec3(0.3, 0.5, 0.25)});
    body.integrate(2);

    std::cout << "Rigid Body state after applying force:" << std::endl;
    std::cout << " Position: " << glm::to_string(body.getPosition()) << std::endl;
    std::cout << " Velocity: " << glm::to_string(body.getVelocity()) << std::endl;
    std::cout << " Rotation (Euler angles): " << glm::to_string(glm::degrees(body.getEulerRotation())) << std::endl;
    std::cout << " Angular Velocity: " << glm::to_string(body.getAngularVelocity()) << std::endl << std::endl;

    glm::vec3 localPoint(-0.3f, -0.5f, -0.25f);
    std::cout << "Point " << glm::to_string(localPoint) << ":" << std::endl;
    std::cout << " World Position: " << glm::to_string(body.getWorldPosition(localPoint)) << std::endl;
    std::cout << " World Velocity: " << glm::to_string(body.getWorldVelocity(localPoint)) << std::endl;
}
