#include "Cloth.h"
#include <iostream>

Cloth::Cloth(int width, int length, float spacing) {
    width /= spacing;
    length /= spacing;

    points.reserve(width * length);
    glm::vec3 startPos(-spacing*(length-1)/2.0f, 0.0f, 0.0f);

    for (int i = 0; i < length; i++) {
        startPos.y = -spacing*(width-1)/2.0f;

        for (int j = 0; j < width; j++) {
            points.emplace_back(startPos);
            startPos.y += spacing;
        }

        startPos.x += spacing;
    }

    springs.reserve((width - 1) * length + (length - 1) * width);
    for (int i = 0; i < length; i++) {
        for (int j = 0; j < width; j++) {
            if (j < width - 1) {
                springs.emplace_back(&points[i*width + j], &points[i*width + (j + 1)], 1.0f, 0.2f);
            }
            if (i < length - 1) {
                springs.emplace_back(&points[i*width + j], &points[(i + 1)*width + j], 1.0f, 0.2f);
            }
        }
    }
}

void Cloth::draw(Renderer &renderer) {
    for (const Spring &spring : springs) {
        renderer.drawLine(spring.getPoint1()->getPosition(), spring.getPoint2()->getPosition(), glm::vec3(1));
    }
}

void Cloth::integrateEuler(float dt) {
    for (Point& point : points) point.clearForce();
    for (Spring& s : springs) s.apply();
    for (Point& point : points) point.integrateEuler(dt);
}

void Cloth::integrateMidpoint(float dt) {
    std::vector<Point> initial_points;

    for (Point& point : points) {
        initial_points.push_back(Point(point));
        point.clearForce();
    }

    for (Spring& s : springs) s.apply();
    
    for (Point& point : points) {
        point.integrateEuler(dt / 2.0f);
        point.clearForce();
    }

    for (Spring& s : springs) s.apply();
    
    for (size_t i = 0; i < points.size(); i++) {
        points[i].setPosition(initial_points[i].getPosition() + points[i].getVelocity() * dt);
        points[i].setVelocity(initial_points[i].getVelocity() + points[i].getAcceleration() * dt);
    }
}