#pragma once
#include <glm/glm.hpp>

class Inertia
{
public:
    enum ObjectType
    {
        SOLID_CUBOID,
        SOLID_SPHERE
    };

    static glm::mat3 getInertiaTensor(ObjectType objectType, float mass, glm::vec3 dimensions);
    static glm::mat3 getInertiaTensor(ObjectType objectType, float mass, float radius);
};
