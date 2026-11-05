
#include "CollisionManager.h"
#include <math.h>

void CollisionManager::Init()
{
    Clear();
}

void CollisionManager::Clear()
{
    platforms.clear();
    spheres.clear();
}

int CollisionManager::AddPlatform(VECTOR center, float halfWidth, float halfDepth, float topY)
{
    Platform platform;
    platform.center = center;
    platform.halfWidth = halfWidth;
    platform.halfDepth = halfDepth;
    platform.topY = topY;

    platforms.push_back(platform);

    return static_cast<int>(platforms.size()) - 1;
}

int CollisionManager::AddSphere(VECTOR center, float radius)
{
    Sphere sphere;
    sphere.center = center;
    sphere.radius = radius;

    spheres.push_back(sphere);

    return static_cast<int>(spheres.size()) - 1;
}

CollisionManager::LandingResult CollisionManager::CheckLanding(
    VECTOR previousPos,
    VECTOR currentPos,
    float playerRadius
) const
{
    LandingResult result;
    result.hit = false;
    result.groundY = 0.0f;
    result.platformIndex = -1;

    if (currentPos.y >= previousPos.y)
    {
        return result;
    }

    float previousFootY = previousPos.y - playerRadius;
    float currentFootY = currentPos.y - playerRadius;

    for (int i = 0; i < static_cast<int>(platforms.size()); i++)
    {
        const Platform& platform = platforms[i];

        if (previousFootY < platform.topY || currentFootY > platform.topY)
        {
            continue;
        }

        float dx = fabsf(currentPos.x - platform.center.x);
        float dz = fabsf(currentPos.z - platform.center.z);

        if (dx > platform.halfWidth || dz > platform.halfDepth)
        {
            continue;
        }

        result.hit = true;
        result.groundY = platform.topY + playerRadius;
        result.platformIndex = i;

        return result;
    }

    return result;
}

bool CollisionManager::CheckSphereCollision(VECTOR center, float radius, int sphereIndex) const
{
    if (sphereIndex < 0 || sphereIndex >= static_cast<int>(spheres.size()))
    {
        return false;
    }

    const Sphere& sphere = spheres[sphereIndex];

    return VSize(VSub(center, sphere.center)) <= radius + sphere.radius;
}

int CollisionManager::GetPlatformCount() const
{
    return static_cast<int>(platforms.size());
}

int CollisionManager::GetSphereCount() const
{
    return static_cast<int>(spheres.size());
}
