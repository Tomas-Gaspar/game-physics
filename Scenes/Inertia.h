#pragma once
#include <glm/glm.hpp>

class Inertia
{
public:
    enum ObjectType
    {
        SOLID_CUBOID,
    };

    static glm::mat3 getInertiaTensor(ObjectType objectType, float mass, glm::vec3 dimensions);
};
