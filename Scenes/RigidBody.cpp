#include "RigidBody.h"

RigidBody::RigidBody(glm::vec3 position, glm::vec3 velocity, glm::vec3 rotation, 
    glm::vec3 angularMomentum, float mass, glm::mat3 inertia)
    : position(position), velocity(velocity), rotation(glm::quat(rotation)),
      angularMomentum(angularMomentum), mass(mass)
{
    glm::mat3 rotMat = glm::mat3_cast(this->rotation);
    inverseInertia = rotMat * glm::inverse(inertia) * glm::transpose(rotMat);

    angularVelocity = inverseInertia * angularMomentum;
}

void RigidBody::applyForces(std::vector<Force> forces, float dt)
{
    glm::vec3 force(0.0f);
    glm::vec3 torque(0.0f);

    for (const Force& f : forces)
    {
        force += f.force;
        torque += glm::cross(f.applicationPoint - position, f.force);
    }

    position += velocity * dt;
    velocity += (force / mass) * dt;

    rotation += glm::quat(0, angularVelocity) * rotation * (dt / 2.0f);
    rotation = glm::normalize(rotation);

    angularMomentum += torque * dt;

    glm::mat3 rotMat = glm::mat3_cast(rotation);
    inverseInertia = rotMat * inverseInertia * glm::transpose(rotMat);

    angularVelocity = inverseInertia * angularMomentum;
}

glm::vec3 RigidBody::getPosition() const
{
    return position;
}

glm::vec3 RigidBody::getVelocity() const
{
    return velocity;
}

glm::vec3 RigidBody::getRotation() const
{
    return glm::eulerAngles(rotation);
}

glm::vec3 RigidBody::getAngularVelocity() const
{
    return angularVelocity;
}

glm::vec3 RigidBody::getWorldPosition(glm::vec3 localPoint) const
{
    return position + rotation * localPoint;
}

glm::vec3 RigidBody::getWorldVelocity(glm::vec3 localPoint) const
{
    return velocity + glm::cross(angularVelocity, localPoint);
}