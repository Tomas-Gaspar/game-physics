#pragma once
#include <glm/glm.hpp>

#include "Point.h"

class Spring
{
private:
    Point* point1;
    Point* point2;

    float stiffness;
    float restLength;
    float damping;

public:
    Spring(Point* point1, Point* point2, float stiffness, float restLength, float damping = 0.0f);

    void apply();
    
    Point* getPoint1() const;
    Point* getPoint2() const;
};