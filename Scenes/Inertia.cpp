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
        return glm::mat3(1.0f);
    }
}