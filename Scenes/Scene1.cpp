#include "Scene1.h"

#include <glm/gtx/string_cast.hpp>

void Scene1::init()
{
    Point p0_midpoint = Point(glm::vec3(0), glm::vec3(-1, 0, 0));
    Point p0_euler = p0_midpoint;
    
    Point p1_midpoint = Point(glm::vec3(0, 2, 0), glm::vec3(1, 0, 0));
    Point p1_euler = p1_midpoint;

    Spring spring_midpoint(&p0_midpoint, &p1_midpoint, 40.0f, 1.0f);
    Spring spring_euler(&p0_euler, &p1_euler, 40.0f, 1.0f);

    printPoint(p0_midpoint, "0");
    printPoint(p1_midpoint, "1");
    std::cout << std::endl;

    std::cout << "After 0.1s using Midpoint Method:" << std::endl;
    std::vector<Point*> points = { &p0_midpoint, &p1_midpoint };
    std::vector<Spring*> springs = { &spring_midpoint };
    integrateMidpoint(points, springs, 0.1f);

    printPoint(p0_midpoint, "0");
    printPoint(p1_midpoint, "1");
    std::cout << std::endl;

    spring_euler.apply();
    std::cout << "After 0.1s using Euler Method:" << std::endl;
    p0_euler.integrateEuler(0.1f);
    p1_euler.integrateEuler(0.1f);

    printPoint(p0_euler, "0");
    printPoint(p1_euler, "1");
}

void Scene1::printPoint(const Point point, const std::string label) {
    std::cout << "Masspoint " << label << std::endl;
    std::cout << "position: " << glm::to_string(point.getPosition()) << std::endl;
    std::cout << "velocity: " << glm::to_string(point.getVelocity()) << std::endl;
}