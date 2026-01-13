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

float Point::getMass() const {
    return mass;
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
    force = glm::vec3(0, 0, gravityEnabled * -9.81 * mass);
}

void Point::enableGravity() {
    gravityEnabled = true;
}

void Point::integrateEuler(float dt) {
    position += velocity * dt;
    velocity += getAcceleration() * dt;
}
