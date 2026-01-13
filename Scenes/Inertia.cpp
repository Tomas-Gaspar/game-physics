#include "Inertia.h"

glm::mat3 Inertia::getInertiaTensor(Inertia::ObjectType objectType, float mass, glm::vec3 dimensions)
{
    switch (objectType)
    {
    case Inertia::SOLID_CUBOID:
        return (1.0f / 12.0f) * mass * glm::mat3(
            dimensions.y * dimensions.y + dimensions.z * dimensions.z, 0, 0,
            0, dimensions.x * dimensions.x + dimensions.z * dimensions.z, 0,
            0, 0, dimensions.x * dimensions.x + dimensions.y * dimensions.y);
    default:
        throw "Unsupported object type";
    }
}

glm::mat3 Inertia::getInertiaTensor(Inertia::ObjectType objectType, float mass, float radius)
{
    switch (objectType)
    {
    case Inertia::SOLID_SPHERE:
    {
        float coefficient = (2.0f / 5.0f) * mass * radius * radius;
        return coefficient * glm::mat3(
            1, 0, 0,
            0, 1, 0,
            0, 0, 1);
    }
    default:
        throw "Unsupported object type";
    }
}
