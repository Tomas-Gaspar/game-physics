#pragma once
#include <vector>
#include "Renderer.h"
#include "Point.h"
#include "Spring.h"
#include "RigidBody.h"

class Cloth
{
public:
    Cloth(int width, int length, float spacing = 0.2f);

    void draw(Renderer &renderer);

    void integrateEuler(float dt);
    void integrateMidpoint(float dt);

    void checkSphereCollision(RigidBody &sphere);
private:
    std::vector<Point> points;
    std::vector<Spring> springs;

    int width;
    int length;
};