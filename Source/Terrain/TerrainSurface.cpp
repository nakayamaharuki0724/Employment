#include "TerrainSurface.h"
#include <cmath>

namespace
{
    VECTOR Add(VECTOR a, VECTOR b)
    {
        return VGet(a.x + b.x, a.y + b.y, a.z + b.z);
    }

    VECTOR Sub(VECTOR a, VECTOR b)
    {
        return VGet(a.x - b.x, a.y - b.y, a.z - b.z);
    }

    VECTOR Scale(VECTOR v, float s)
    {
        return VGet(v.x * s, v.y * s, v.z * s);
    }

    float Dot(VECTOR a, VECTOR b)
    {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    VECTOR Cross(VECTOR a, VECTOR b)
    {
        return VGet(
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        );
    }

    float Length(VECTOR v)
    {
        return std::sqrt(Dot(v, v));
    }

    VECTOR Normalize(VECTOR v)
    {
        float length = Length(v);

        if (length <= 0.00001f)
        {
            return VGet(0, 0, 0);
        }

        return Scale(v, 1.0f / length);
    }
}

void TerrainSurface::Clear()
{
    triangles.clear();
}

int TerrainSurface::AddTriangle(VECTOR a, VECTOR b, VECTOR c, bool twoSided)
{
    Triangle triangle;
    triangle.a = a;
    triangle.b = b;
    triangle.c = c;
    triangle.twoSided = twoSided;
    triangle.normal = Normalize(Cross(Sub(b, a), Sub(c, a)));

    triangles.push_back(triangle);

    return static_cast<int>(triangles.size()) - 1;
}

void TerrainSurface::AddQuad(VECTOR a, VECTOR b, VECTOR c, VECTOR d, bool twoSided)
{
    AddTriangle(a, b, c, twoSided);
    AddTriangle(a, c, d, twoSided);
}

bool TerrainSurface::Raycast(VECTOR origin, VECTOR direction, float maxDistance, SurfaceHit& result) const
{
    result.hit = false;
    result.point = VGet(0, 0, 0);
    result.normal = VGet(0, 1, 0);
    result.distance = maxDistance;
    result.triangleIndex = -1;

    direction = Normalize(direction);

    if (Length(direction) <= 0.00001f || maxDistance <= 0.0f)
    {
        return false;
    }

    float closestDistance = maxDistance;

    for (int i = 0; i < static_cast<int>(triangles.size()); i++)
    {
        const Triangle& triangle = triangles[i];

        VECTOR edge1 = Sub(triangle.b, triangle.a);
        VECTOR edge2 = Sub(triangle.c, triangle.a);
        VECTOR p = Cross(direction, edge2);

        float determinant = Dot(edge1, p);

        if (triangle.twoSided)
        {
            if (std::fabs(determinant) < 0.00001f)
            {
                continue;
            }
        }
        else if (determinant < 0.00001f)
        {
            continue;
        }

        float inverseDeterminant = 1.0f / determinant;
        VECTOR t = Sub(origin, triangle.a);

        float u = Dot(t, p) * inverseDeterminant;

        if (u < 0.0f || u > 1.0f)
        {
            continue;
        }

        VECTOR q = Cross(t, edge1);
        float v = Dot(direction, q) * inverseDeterminant;

        if (v < 0.0f || u + v > 1.0f)
        {
            continue;
        }

        float distance = Dot(edge2, q) * inverseDeterminant;

        if (distance < 0.0f || distance > closestDistance)
        {
            continue;
        }

        closestDistance = distance;

        result.hit = true;
        result.point = Add(origin, Scale(direction, distance));
        result.normal = triangle.normal;
        result.distance = distance;
        result.triangleIndex = i;
    }

    return result.hit;
}

int TerrainSurface::GetTriangleCount() const
{
    return static_cast<int>(triangles.size());
}

const TerrainSurface::Triangle* TerrainSurface::GetTriangle(int index) const
{
    if (index < 0 || index >= static_cast<int>(triangles.size()))
    {
        return nullptr;
    }

    return &triangles[index];
}