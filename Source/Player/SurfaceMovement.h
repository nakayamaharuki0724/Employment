#pragma once
#include "DxLib.h"
#include "../Terrain/TerrainSurface.h"

class SurfaceMovement
{
public:
    void Init(float surfaceOffset = 0.5f, float probeDistance = 3.0f);
    void Detach();

    bool Attach(VECTOR& position, const TerrainSurface& terrain);

    // 地形に沿って移動する
    bool MoveAlongSurface
    (
        VECTOR& position,
        VECTOR desiredDirection,
        float moveDistance,
        const TerrainSurface& terrain
    );

    bool IsAttached() const;
    VECTOR GetNormal() const;
    VECTOR GetForward() const;

    void SetSurfaceOffset(float offset);

private:
    // 地形にくっついているか
    bool attached;

    // 今くっついている地形の法線と前方向
    VECTOR normal;
    VECTOR forward;

    // 地形にくっつく時どこくらい離すか
    // 周囲の地形をどこまでさがすか
    float surfaceOffset;
    float probeDistance;

    // 近くの地形をさがす
    bool FindNearbySurface
    (
        VECTOR position,
        VECTOR preferredDirection,
        const TerrainSurface& terrain,
        TerrainSurface::SurfaceHit& bestHit
    ) const;
};