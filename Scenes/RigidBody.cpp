#include "RigidBody.h"

RigidBody::RigidBody(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale, 
    glm::vec3 velocity, glm::vec3 angularMomentum, float mass, glm::mat3 inertia)
    : position(position), rotation(glm::quat(rotation)), scale(scale), 
      velocity(velocity), angularMomentum(angularMomentum), mass(mass),
      inverseInertiaBodySpace(glm::inverse(inertia))
{
    glm::mat3 rotMat = glm::mat3_cast(this->rotation);
    inverseInertia = rotMat * inverseInertiaBodySpace * glm::transpose(rotMat);

    angularVelocity = inverseInertia * angularMomentum;
}

void RigidBody::applyForce(Force force)
{
    this->force += force.intensity;
    this->torque += glm::cross(force.applicationPoint - position, force.intensity);
}

void RigidBody::clearForces()
{
    force = glm::vec3(0);
    torque = glm::vec3(0);
}

void RigidBody::integrate(float dt)
{
    position += velocity * dt;
    velocity += (force / mass) * dt;

    rotation += glm::quat(0, angularVelocity) * rotation * (dt / 2.0f);
    rotation = glm::normalize(rotation);

    angularMomentum += torque * dt;

    glm::mat3 rotMat = glm::mat3_cast(rotation);
    inverseInertia = rotMat * inverseInertiaBodySpace * glm::transpose(rotMat);

    angularVelocity = inverseInertia * angularMomentum;
}

void RigidBody::resolveCollisionWith(RigidBody* other, const CollisionInfo& info, float restitution)
{
    float velocityAlongNormal = other ? 
        glm::dot(velocity - other->velocity, info.normalWorld) : 
        glm::dot(velocity, info.normalWorld);

    if (velocityAlongNormal > 0) return;

    float numerator = -(1.0f + restitution) * velocityAlongNormal;

    glm::vec3 relativeContactPointA = info.collisionPointWorld - position;
    glm::vec3 angularA = glm::cross( 
        inverseInertia * glm::cross(relativeContactPointA, info.normalWorld), 
        relativeContactPointA
    );

    float denominator = (1.0f / mass) + glm::dot(info.normalWorld, angularA);

    glm::vec3 relativeContactPointB;
    glm::vec3 angularB;
    if (other)
    {
        relativeContactPointB = info.collisionPointWorld - other->position;
        angularB = glm::cross(
            other->inverseInertia * glm::cross(relativeContactPointB, info.normalWorld), 
            relativeContactPointB
        );
        denominator += (1.0f / other->mass) + glm::dot(info.normalWorld, angularB);
    }

    float j = numerator / denominator;

    velocity += j * info.normalWorld / mass;
    if (other)
        other->velocity -= j * info.normalWorld / other->mass;

    angularMomentum += glm::cross(relativeContactPointA, j * info.normalWorld);
    if (other)
        other->angularMomentum -= glm::cross(relativeContactPointB, j * info.normalWorld);

    angularVelocity = inverseInertia * angularMomentum;
    if (other)
        other->angularVelocity = other->inverseInertia * other->angularMomentum;
}

void RigidBody::collideWith(RigidBody &other, CollisionInfo info, float restitution)
{
    resolveCollisionWith(&other, info, restitution);
}

void RigidBody::collideWithStatic(CollisionInfo info, float restitution)
{
    resolveCollisionWith(nullptr, info, restitution);
}

void RigidBody::collideWithMassPoint(Point& point, CollisionInfo info, float restitution)
{
    RigidBody tempBody(
        point.getPosition(), glm::vec3(0), glm::vec3(1), 
        point.getVelocity(), glm::vec3(0), point.getMass()
    );

    resolveCollisionWith(&tempBody, info, restitution);

    point.setVelocity(point.getVelocity() + tempBody.velocity);
}

glm::vec3 RigidBody::getPosition() const
{
    return position;
}

glm::quat RigidBody::getRotation() const
{
    return rotation;
}

glm::vec3 RigidBody::getScale() const
{
    return scale;
}

glm::vec3 RigidBody::getEulerRotation() const
{
    return glm::eulerAngles(rotation);
}

glm::vec3 RigidBody::getVelocity() const
{
    return velocity;
}

glm::vec3 RigidBody::getAngularVelocity() const
{
    return angularVelocity;
}

float RigidBody::getMass() const
{
    return mass;
}

glm::vec3 RigidBody::getWorldPosition(glm::vec3 localPoint) const
{
    return position + rotation * localPoint;
}

glm::vec3 RigidBody::getWorldVelocity(glm::vec3 localPoint) const
{
    return velocity + glm::cross(angularVelocity, localPoint);
}

glm::mat4 RigidBody::getWorldMatrix() const
{
    glm::mat4 rotationMat = glm::mat4_cast(rotation);
    glm::mat4 scaleMat = glm::scale(glm::mat4(1.0f), scale);
    glm::mat4 translationMat = glm::translate(glm::mat4(1.0f), position);
    return translationMat * rotationMat * scaleMat;
}

void RigidBody::setPosition(const glm::vec3& pos)
{
    position = pos;
}