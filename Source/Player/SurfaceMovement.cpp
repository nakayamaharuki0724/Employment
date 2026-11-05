#include "SurfaceMovement.h"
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

    VECTOR ProjectOnPlane(VECTOR v, VECTOR n)
    {
        return Sub(v, Scale(n, Dot(v, n)));
    }
}

void SurfaceMovement::Init(float offset, float probe)
{
    attached = false;
    normal = VGet(0, 1, 0);
    forward = VGet(0, 0, 1);
    surfaceOffset = offset;
    probeDistance = probe;
}

void SurfaceMovement::Detach()
{
    attached = false;
}

bool SurfaceMovement::FindNearbySurface(
    VECTOR position,
    VECTOR preferredDirection,
    const TerrainSurface& terrain,
    TerrainSurface::SurfaceHit& bestHit
) const
{
    VECTOR directions[] =
    {
        VGet(0, -1, 0),
        VGet(0, 1, 0),
        VGet(1, 0, 0),
        VGet(-1, 0, 0),
        VGet(0, 0, 1),
        VGet(0, 0, -1),
        normal,
        VGet(-normal.x, -normal.y, -normal.z),
        Normalize(preferredDirection)
    };

    bool found = false;
    float bestDistance = probeDistance * 2.0f + 0.001f;

    for (VECTOR direction : directions)
    {
        direction = Normalize(direction);

        if (Length(direction) <= 0.00001f)
        {
            continue;
        }

        VECTOR origin = Add(position, Scale(direction, probeDistance));

        TerrainSurface::SurfaceHit hit;

        if (!terrain.Raycast(
            origin,
            Scale(direction, -1.0f),
            probeDistance * 2.0f,
            hit))
        {
            continue;
        }

        float distance = Length(Sub(position, hit.point));

        if (distance < bestDistance)
        {
            bestDistance = distance;
            bestHit = hit;
            found = true;
        }
    }

    return found;
}

bool SurfaceMovement::Attach(VECTOR& position, const TerrainSurface& terrain)
{
    TerrainSurface::SurfaceHit hit;

    if (!FindNearbySurface(position, VGet(0, -1, 0), terrain, hit))
    {
        attached = false;
        return false;
    }

    normal = hit.normal;
    position = Add(hit.point, Scale(normal, surfaceOffset));
    attached = true;

    return true;
}

bool SurfaceMovement::MoveAlongSurface(
    VECTOR& position,
    VECTOR desiredDirection,
    float moveDistance,
    const TerrainSurface& terrain
)
{
    if (!attached && !Attach(position, terrain))
    {
        return false;
    }

    if (Length(desiredDirection) <= 0.00001f)
    {
        return true;
    }

    VECTOR tangent = ProjectOnPlane(desiredDirection, normal);

    if (Length(tangent) < 0.0001f)
    {
        if (std::fabs(normal.y) < 0.7f)
        {
            tangent = ProjectOnPlane(VGet(0, 1, 0), normal);
        }
        else
        {
            tangent = ProjectOnPlane(forward, normal);
        }
    }

    tangent = Normalize(tangent);

    if (Length(tangent) <= 0.00001f)
    {
        return true;
    }

    VECTOR nextPosition = Add(position, Scale(tangent, moveDistance));

    TerrainSurface::SurfaceHit hit;

    if (!FindNearbySurface(nextPosition, tangent, terrain, hit))
    {
        attached = false;
        position = nextPosition;
        return false;
    }

    normal = hit.normal;
    position = Add(hit.point, Scale(normal, surfaceOffset));

    VECTOR nextForward = Normalize(ProjectOnPlane(tangent, normal));

    if (Length(nextForward) > 0.00001f)
    {
        forward = nextForward;
    }

    return true;
}

bool SurfaceMovement::IsAttached() const
{
    return attached;
}

VECTOR SurfaceMovement::GetNormal() const
{
    return normal;
}

VECTOR SurfaceMovement::GetForward() const
{
    return forward;
}

void SurfaceMovement::SetSurfaceOffset(float offset)
{
    surfaceOffset = offset;
}