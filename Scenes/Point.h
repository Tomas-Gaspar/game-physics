#pragma once
#include <glm/glm.hpp>

class Point
{
private:
    glm::vec3 position;
    glm::vec3 velocity;
    glm::vec3 force;

    float mass;
    float damping;

    bool gravityEnabled = false;

public:
    Point(glm::vec3 position = glm::vec3(0), glm::vec3 velocity = glm::vec3(0),
          glm::vec3 force = glm::vec3(0), float mass = 1.0f, float damping = 0.0f);

    glm::vec3 getPosition() const;
    glm::vec3 getVelocity() const;
    glm::vec3 getForce() const;
    glm::vec3 getAcceleration() const;
    float getMass() const;

    void setPosition(glm::vec3 position);
    void setVelocity(glm::vec3 velocity);
    void setForce(glm::vec3 force);
    void clearForce();
    void enableGravity();

    void integrateEuler(float dt);
};