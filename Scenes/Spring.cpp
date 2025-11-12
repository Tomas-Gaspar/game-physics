#include "Spring.h"

Spring::Spring(Point* point1, Point* point2, float stiffness, float restLength) :
    point1(point1), point2(point2), stiffness(stiffness), restLength(restLength) {}

void Spring::apply() {
    glm::vec3 vec = point2->getPosition() - point1->getPosition();
    glm::vec3 dir = glm::normalize(vec);
    float currentLenght = glm::length(vec);

    glm::vec3 force = stiffness * (currentLenght - restLength) * dir;
    point1->setForce(point1->getForce() + force);
    point2->setForce(point2->getForce() - force);
}

Point* Spring::getPoint1() const {
    return point1;
}

Point* Spring::getPoint2() const {
    return point2;
}