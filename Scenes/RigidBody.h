#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <vector>
#include "src/util/CollisionInfo.h"
#include "Point.h"

struct Force
{
    glm::vec3 intensity;
    glm::vec3 applicationPoint;
};

class RigidBody
{
private:
    glm::vec3 position;
    glm::quat rotation;
    glm::vec3 scale;
    glm::vec3 velocity;
    glm::vec3 angularVelocity;
    glm::vec3 angularMomentum;
    glm::mat3 inverseInertia;
    glm::mat3 inverseInertiaBodySpace;

    float mass;

    glm::vec3 force = glm::vec3(0);
    glm::vec3 torque = glm::vec3(0);

    void resolveCollisionWith(RigidBody* other, const CollisionInfo& info, float restitution);
public:
    RigidBody(glm::vec3 position = glm::vec3(0), glm::vec3 rotation = glm::vec3(0), glm::vec3 scale = glm::vec3(1),
        glm::vec3 velocity = glm::vec3(0), glm::vec3 angularMomentum = glm::vec3(0), float mass = 1.0f, 
        glm::mat3 inertia = glm::mat3(1)
    );

    void applyForce(Force force);
    void clearForces();
    void integrate(float dt);
    void collideWith(RigidBody &other, CollisionInfo info, float restitution = 0.5f);
    void collideWithStatic(CollisionInfo info, float restitution = 0.5f);
    void collideWithMassPoint(Point& point, CollisionInfo info, float restitution = 0.5f);

    glm::vec3 getPosition() const;
    glm::quat getRotation() const;
    glm::vec3 getScale() const;
    glm::vec3 getVelocity() const;
    glm::vec3 getEulerRotation() const;
    glm::vec3 getAngularVelocity() const;
    float getMass() const;

    glm::vec3 getWorldPosition(glm::vec3 localPoint) const;
    glm::vec3 getWorldVelocity(glm::vec3 localPoint) const;
    glm::mat4 getWorldMatrix() const;

    void setPosition(const glm::vec3& pos);
};
