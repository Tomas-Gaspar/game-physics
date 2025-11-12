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

public:
    Spring(Point* point1, Point* point2, float stiffness, float restLength);

    void apply();
    
    Point* getPoint1() const;
    Point* getPoint2() const;
};