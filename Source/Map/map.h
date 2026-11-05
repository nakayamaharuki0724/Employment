#pragma once
#include "DxLib.h"
#include "../Terrain/TerrainSurface.h"

class Map
{
public:
    void Init();
    void Update();
    void Draw();
    void Release();

    bool GetGroundHeight(VECTOR pos, float& groundY);
    void ResolveWallCollision(VECTOR& pos, VECTOR oldPos);

    const TerrainSurface& GetTerrainSurface() const;

private:
    TerrainSurface terrainSurface;
};