#pragma once
#include "DxLib.h"
#include <vector>

class TerrainSurface
{
public:
    struct Triangle
    {
        VECTOR a;
        VECTOR b;
        VECTOR c;
        bool twoSided;
        VECTOR normal;
    };

    struct SurfaceHit
    {
        bool hit;
        VECTOR point;
        VECTOR normal;
        float distance;
        int triangleIndex;
    };

    void Clear();

    int AddTriangle(VECTOR a, VECTOR b, VECTOR c, bool twoSided = true);
    void AddQuad(VECTOR a, VECTOR b, VECTOR c, VECTOR d, bool twoSided = true);

    bool Raycast(VECTOR origin, VECTOR direction, float maxDistance, SurfaceHit& result) const;

    int GetTriangleCount() const;
    const Triangle* GetTriangle(int index) const;

private:
    std::vector<Triangle> triangles;
};