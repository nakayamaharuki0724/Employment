#pragma once
#include "DxLib.h"
#include <vector>

class TerrainSurface
{
public:
	// 地形を三角形として表現するための構造体
    struct Triangle
    {
        VECTOR a;
        VECTOR b;
        VECTOR c;
        bool twoSided;
    };

	// レイキャストの結果を格納するための構造体
    struct SurfaceHit
    {
        bool hit;
        VECTOR point;
        VECTOR normal;
        float distance;
        int triangleIndex;
    };

    void Clear();

    // 三角形を追加
    int AddTriangle(VECTOR a, VECTOR b, VECTOR c, bool twoSided = true);
    // 四角形を追加
    void AddQuad(VECTOR a, VECTOR b, VECTOR c, VECTOR d, bool twoSided = true);

	// 地形に対してレイキャストを行う、交差した場合はSurfaceHit構造体に結果を格納する
    bool Raycast(VECTOR origin, VECTOR direction, float maxDistance, SurfaceHit& result) const;

	// 地形の三角形の数を取得
    int GetTriangleCount() const;

private:
    std::vector<Triangle> triangles;
};