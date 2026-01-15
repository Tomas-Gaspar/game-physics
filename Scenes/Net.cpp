#include "Net.h"
#include <glm/gtx/intersect.hpp>

Net::Net(int width, int length, float spacing) {
    width /= spacing;
    length /= spacing;

    this->width = width;
    this->length = length;
    this->spacing = spacing;

    points.reserve(width * length);
    glm::vec3 startPos(-spacing*(length-1)/2.0f, 0.0f, 0.0f);

    for (int i = 0; i < length; i++) {
        startPos.y = -spacing*(width-1)/2.0f;

        for (int j = 0; j < width; j++) {
            points.emplace_back(startPos, glm::vec3(0), glm::vec3(0), 0.01f);
            startPos.y += spacing;
        }

        startPos.x += spacing;
    }

    springs.reserve((width - 1) * length + (length - 1) * width);
    for (int i = 0; i < length; i++) {
        for (int j = 0; j < width; j++) {
            if (j < width - 1) {
                springs.emplace_back(&points[i*width + j], &points[i*width + (j + 1)], 10.0f, spacing, 0.1f);
            }
            if (i < length - 1) {
                springs.emplace_back(&points[i*width + j], &points[(i + 1)*width + j], 10.0f, spacing, 0.1f);
            }
        }
    }
}

void Net::draw(Renderer &renderer) {
    for (const Spring &spring : springs) {
        renderer.drawLine(spring.getPoint1()->getPosition(), spring.getPoint2()->getPosition(), glm::vec3(1));
    }
}

void Net::integrateEuler(float dt) {
    for (Point& point : points) point.clearForce();
    for (Spring& s : springs) s.apply();
    for (size_t i = 0; i < points.size(); i++) {
        if (i < width || i >= points.size() - width || i % width == 0 || (i + 1) % width == 0) {
            continue;
        }
        points[i].integrateEuler(dt);
    }

}

void Net::integrateMidpoint(float dt) {
    std::vector<Point> initial_points;

    for (Point& point : points) {
        initial_points.push_back(Point(point));
        point.clearForce();
    }

    for (Spring& s : springs) s.apply();
    
    for (size_t i = 0; i < points.size(); i++) {
        if (i < width || i >= points.size() - width || i % width == 0 || (i + 1) % width == 0) {
            continue;
        }
        points[i].integrateEuler(dt / 2.0f);
        points[i].clearForce();
    }

    for (Spring& s : springs) s.apply();
    
    for (size_t i = 0; i < points.size(); i++) {
        if (i < width || i >= points.size() - width || i % width == 0 || (i + 1) % width == 0) {
            continue;
        }
        points[i].setPosition(initial_points[i].getPosition() + points[i].getVelocity() * dt);
        points[i].setVelocity(initial_points[i].getVelocity() + points[i].getAcceleration() * dt);
    }
}

void Net::checkSphereCollisions(std::vector<RigidBody> &spheres) {
    for (size_t i = 0; i < points.size(); i++) 
    {
        if (i >= points.size() - width || (i + 1) % width == 0) {
            continue;
        }

        Point& point = points[i];
        for (RigidBody& sphere : spheres) 
        {
            glm::vec3 spherePos = sphere.getPosition();
            float sphereRadius = sphere.getScale().x;

            glm::vec3 toPoint = point.getPosition() - spherePos;
            float dist = glm::length(toPoint);
    
            if (dist < sphereRadius) 
            {   // Point is inside sphere
                glm::vec3 normal = glm::normalize(toPoint);
                glm::vec3 coorectedPos = spherePos + normal * sphereRadius;
    
                CollisionInfo info = {
                    true,
                    coorectedPos,
                    -normal,
                    sphereRadius - dist
                };
    
                sphere.collideWithMassPoint(point, info);
                point.setPosition(coorectedPos);
            } 
            if (dist < sphereRadius + spacing) 
            {   // Near the sphere, check for triangle collisions
                Point* neighbors[3] = {
                    &points[i + 1],
                    &points[i + width],
                    &points[i + width + 1]
                };

                for (int tri = 0; tri < 2; tri++) {
                    glm::vec3 edge1 = neighbors[tri]->getPosition() - point.getPosition();
                    glm::vec3 edge2 = neighbors[tri + 1]->getPosition() - point.getPosition();
                    glm::vec3 planeNormal = glm::normalize(glm::cross(edge1, edge2));
                    glm::vec2 baryPosition;
                    float distance;
                    
                    glm::vec3 toSphere = point.getPosition() - spherePos;
                    if (glm::dot(planeNormal, toSphere) < 0.0f) {
                        planeNormal = -planeNormal;
                    }  

                    bool intersect = glm::intersectRayTriangle(spherePos, planeNormal, point.getPosition(), 
                        neighbors[0]->getPosition(), neighbors[1]->getPosition(), baryPosition, distance);
    
                    if (intersect && distance < sphereRadius) {
                        glm::vec3 intersectionPoint = spherePos + planeNormal * distance;
    
                        CollisionInfo info = {
                            true,
                            intersectionPoint,
                            -planeNormal,
                            sphereRadius - distance
                        };
    
                        sphere.collideWithMassPoint(point, info);
                        sphere.collideWithMassPoint(*neighbors[tri], info);
                        sphere.collideWithMassPoint(*neighbors[tri + 1], info);

                        glm::vec3 correction = planeNormal * (sphereRadius - distance);
                        point.setPosition(point.getPosition() + correction * (1.0f - baryPosition.x - baryPosition.y));
                        neighbors[tri]->setPosition(neighbors[tri]->getPosition() + correction * baryPosition.x);
                        neighbors[tri + 1]->setPosition(neighbors[tri + 1]->getPosition() + correction * baryPosition.y);
                    }
                }

                
            }
        }
    }
}