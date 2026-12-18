#include "Map.h"

void Map::Init()
{
}

void Map::Update()
{
}

void Map::Draw()
{
    const float width = 100.0f;
    const float minZ = -200.0f;
    const float maxZ = 200.0f;

    int color = GetColor(80, 180, 80);

    VECTOR a = VGet(-width, 0.0f, minZ);
    VECTOR b = VGet(width, 0.0f, minZ);
    VECTOR c = VGet(width, 0.0f, maxZ);
    VECTOR d = VGet(-width, 0.0f, maxZ);

    DrawTriangle3D(a, b, c, color, TRUE);
    DrawTriangle3D(a, c, d, color, TRUE);
}

void Map::Release()
{
}

bool Map::GetGroundHeight(VECTOR pos, float& groundY)
{
    const float width = 100.0f;
    const float minZ = -200.0f;
    const float maxZ = 200.0f;

    if (pos.x < -width || pos.x > width ||
        pos.z < minZ || pos.z > maxZ)
    {
        return false;
    }

    groundY = 0.5f;
    return true;
}

void Map::ResolveWallCollision(VECTOR& pos, VECTOR oldPos)
{
}