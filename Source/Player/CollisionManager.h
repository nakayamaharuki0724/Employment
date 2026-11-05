#pragma once
#include "DxLib.h"
#include <vector>

class CollisionManager
{
public:
    struct Platform
    {
        VECTOR center;
        float halfWidth;
        float halfDepth;
        float topY;
    };

    struct Sphere
    {
        VECTOR center;
        float radius;
    };

    struct LandingResult
    {
        bool hit;
        float groundY;
        int platformIndex;
    };

    void Init();
    void Clear();

    int AddPlatform(VECTOR center, float halfWidth, float halfDepth, float topY);
    int AddSphere(VECTOR center, float radius);

    LandingResult CheckLanding(VECTOR previousPos, VECTOR currentPos, float playerRadius) const;
    bool CheckSphereCollision(VECTOR center, float radius, int sphereIndex) const;

    int GetPlatformCount() const;
    int GetSphereCount() const;

private:
    std::vector<Platform> platforms;
    std::vector<Sphere> spheres;
};
