#include "map.h"

void Map::Init()
{
    terrainSurface.Clear();

    const float size = 500.0f;
    const float y = 0.0f;

    terrainSurface.AddQuad(
        VGet(-size, y, -size),
        VGet(size, y, -size),
        VGet(size, y, size),
        VGet(-size, y, size)
    );
}

void Map::Update()
{
}

void Map::Draw()
{
    const float size = 500.0f;
    const float y = 0.0f;
    int color = GetColor(80, 180, 80);

    DrawTriangle3D(
        VGet(-size, y, -size),
        VGet(size, y, -size),
        VGet(-size, y, size),
        color,
        TRUE
    );

    DrawTriangle3D(
        VGet(size, y, -size),
        VGet(size, y, size),
        VGet(-size, y, size),
        color,
        TRUE
    );
}

void Map::Release()
{
    terrainSurface.Clear();
}

bool Map::GetGroundHeight(VECTOR pos, float& groundY)
{
    TerrainSurface::SurfaceHit hit;

    if (!terrainSurface.Raycast(
        VGet(pos.x, pos.y + 2.0f, pos.z),
        VGet(0, -1, 0),
        200.0f,
        hit))
    {
        return false;
    }

    if (hit.normal.y <= 0.5f)
    {
        return false;
    }

    groundY = hit.point.y + 0.5f;

    return true;
}

void Map::ResolveWallCollision(VECTOR& pos, VECTOR oldPos)
{
}

const TerrainSurface& Map::GetTerrainSurface() const
{
    return terrainSurface;
}