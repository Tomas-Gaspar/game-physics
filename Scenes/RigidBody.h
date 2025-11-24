#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <vector>

struct Force
{
    glm::vec3 force;
    glm::vec3 applicationPoint;
};

class RigidBody
{
private:
    glm::vec3 position;
    glm::vec3 velocity;
    glm::quat rotation;
    glm::vec3 angularVelocity;
    glm::vec3 angularMomentum;
    glm::mat3 inverseInertia;

    float mass;
public:
    RigidBody(glm::vec3 position, glm::vec3 velocity, glm::vec3 rotation, 
        glm::vec3 angularMomentum, float mass, glm::mat3 inertia);

    void applyForces(std::vector<Force> forces, float dt);

    glm::vec3 getPosition() const;
    glm::vec3 getVelocity() const;
    glm::vec3 getRotation() const;
    glm::vec3 getAngularVelocity() const;

    glm::vec3 getWorldPosition(glm::vec3 localPoint) const;
    glm::vec3 getWorldVelocity(glm::vec3 localPoint) const;
};
