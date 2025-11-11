#include "Point.h"

Point::Point(glm::vec3 position, glm::vec3 velocity, glm::vec3 force, float mass, float damping) :
    mass(mass), position(position), velocity(velocity), force(force) , damping(damping) {}

glm::vec3 Point::getPosition() const {
    return position;
}

glm::vec3 Point::getVelocity() const {
    return velocity;
}

glm::vec3 Point::getForce() const {
    return force;
}

glm::vec3 Point::getAcceleration() const {
    return force / mass;
}

void Point::setPosition(glm::vec3 position) {
    this->position = position;
}

void Point::setVelocity(glm::vec3 velocity) {
    this->velocity = velocity;
}

void Point::setForce(glm::vec3 force) {
    this->force = force;
}

void Point::clearForce() {
    this->force = glm::vec3(0);
}

void Point::integrateEuler(float dt) {
    velocity += getAcceleration() * dt;
    position += velocity * dt;
}

void Point::integrateMidpoint(float dt) {
    glm::vec3 midPosition = position + velocity * (dt / 2.0f);
    glm::vec3 midVelocity = velocity + getAcceleration() * (dt / 2.0f);

    position += midVelocity * dt;
    velocity += 0; // TODO - will  be affected by forces
}