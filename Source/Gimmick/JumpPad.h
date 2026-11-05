#pragma once
#include "DxLib.h"

class Player;
class CollisionManager;

class JumpPad
{
public:
    // CollisionManager を渡して初期化（nullptr 可）
    void Init(VECTOR startPos, VECTOR startDirection, CollisionManager* manager);
    void Update(Player* player);
    void Draw();
    void Release();

    // オプション
    void SetDebugDraw(bool enable) { debugDraw = enable; }
    void SetLaunchPower(float p) { launchPower = p; }
    void SetPlatformSize(float halfWidth, float halfDepth)
    {
        platformHalfWidth = halfWidth;
        platformHalfDepth = halfDepth;
    }

private:
    int platformIndex = -1;

    // 判定基準と描画位置
    VECTOR basePos = VGet(0, 0, 0);
    VECTOR pos = VGet(0, 0, 0);
    VECTOR direction = VGet(0, 1, 0);
    VECTOR platformPos = VGet(0, 0, 0);

    // 視覚のみの高さオフセット
    float modelHeightOffset = 2.0f;

    // 四角判定サイズ
    float platformHalfWidth = 4.0f;
    float platformHalfDepth = 4.0f;

    // バンパーの厚み
    float platformThickness = 1.6f;

    bool isTrampoline = true;
    bool wasTouching = false;

    // 発射力
    float launchPower = 8.0f;

    CollisionManager* collisionManager = nullptr;

    // デバッグ描画（赤枠）
    bool debugDraw = true;
};
