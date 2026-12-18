#include "JumpPad.h"
#include "../Player/Player.h"
#include "../Player/CollisionManager.h"
#include <math.h>

// 定数
static const float DEFAULT_PLAYER_RADIUS = 0.5f;
static const float BUMPER_NORMAL_EPS = 0.1f;

void JumpPad::Init(VECTOR startPos, VECTOR startDirection, CollisionManager* manager)
{
    collisionManager = manager;

    // 判定基準位置（地面側）
    basePos = startPos;

    // 視覚位置は basePos を上げたもの（モデル無し）
    pos = basePos;
    pos.y += modelHeightOffset;

    if (VSize(startDirection) > 0.0f)
    {
        direction = VNorm(startDirection);
    }
    else
    {
        direction = VGet(0, 1, 0);
    }

    isTrampoline = direction.y > 0.7f;

    // 判定中心は basePos（トランポリンは上面中央、バンパーは basePos に対して法線オフセット可能）
    platformPos = isTrampoline ? VAdd(basePos, VGet(0, 0.0f, 0)) : VAdd(basePos, VScale(direction, 0.0f));

    // トランポリンなら CollisionManager に四角プラットフォーム登録
    if (isTrampoline && collisionManager != nullptr)
    {
        platformIndex = collisionManager->AddPlatform(platformPos, platformHalfWidth, platformHalfDepth, platformPos.y);
    }
    else
    {
        platformIndex = -1;
    }

    wasTouching = false;
}

void JumpPad::Update(Player* player)
{
    if (player == nullptr)
    {
        return;
    }

    VECTOR playerPos = player->GetPos();
    VECTOR previousPos = player->GetPreviousPos();

    bool touching = false;

    if (isTrampoline)
    {
        // トランポリンは CollisionManager の CheckLanding を利用（足元で着地検出）
        if (collisionManager != nullptr && platformIndex >= 0)
        {
            CollisionManager::LandingResult result =
                collisionManager->CheckLanding(previousPos, playerPos, DEFAULT_PLAYER_RADIUS);

            if (result.hit && result.platformIndex == platformIndex)
            {
                touching = true;

                if (!wasTouching)
                {
                    // 乗った瞬間のログ
                    printfDx("JumpPad hit: platformIndex=%d groundY=%.2f\n",
                        result.platformIndex, result.groundY);
                }

                // 着地させたあと発射する
                player->LandOnGimmick(result.groundY);
                player->LaunchFromGimmick(VGet(0, -1, 0), launchPower);
            }
        }
    }
    else
    {
        // バンパー（壁向き）の四角当たり判定（法線方向と面内距離で判定）
        VECTOR diff = VSub(playerPos, platformPos);

        float normalDistance = diff.x * direction.x + diff.y * direction.y + diff.z * direction.z;

        VECTOR tangentDifference = VSub(diff, VScale(direction, normalDistance));
        float tangentDistance = VSize(tangentDifference);

        bool insideRadius = tangentDistance <= platformHalfWidth;
        bool withinNormal = normalDistance >= -1.5f && normalDistance <= platformThickness;

        VECTOR previousDiff = VSub(previousPos, platformPos);
        float previousNormalDistance = previousDiff.x * direction.x + previousDiff.y * direction.y + previousDiff.z * direction.z;

        bool crossedFront = previousNormalDistance > 0.0f && normalDistance <= 0.0f;

        if (insideRadius && withinNormal && (crossedFront || normalDistance <= 0.0f))
        {
            touching = true;

            if (!wasTouching)
            {
                // 当たったらログ出力して発射
                printfDx("JumpPad bumper hit at pos=(%.2f,%.2f,%.2f)\n",
                    platformPos.x, platformPos.y, platformPos.z);

                player->LaunchFromGimmick(direction, launchPower);
            }
        }
    }

    wasTouching = touching;
}

void JumpPad::Draw()
{
    if (!debugDraw) return;

    unsigned int outline = GetColor(255, 0, 0);

    if (isTrampoline)
    {
        float hx = platformHalfWidth;
        float hz = platformHalfDepth;
        float topY = basePos.y + 0.01f;

        VECTOR a = VGet(basePos.x - hx, topY, basePos.z - hz);
        VECTOR b = VGet(basePos.x + hx, topY, basePos.z - hz);
        VECTOR c = VGet(basePos.x + hx, topY, basePos.z + hz);
        VECTOR d = VGet(basePos.x - hx, topY, basePos.z + hz);

        DrawLine3D(a, b, outline);
        DrawLine3D(b, c, outline);
        DrawLine3D(c, d, outline);
        DrawLine3D(d, a, outline);
    }
    else
    {
        VECTOR right = VGet(direction.z, 0.0f, -direction.x);
        if (VSize(right) <= 1e-6f) right = VGet(1, 0, 0);
        right = VNorm(right);
        VECTOR up = VGet(0, 1, 0);
        VECTOR center = platformPos;

        VECTOR p1 = VAdd(VAdd(center, VScale(right, -platformHalfWidth)), VScale(up, -platformHalfDepth * 0.5f));
        VECTOR p2 = VAdd(VAdd(center, VScale(right, platformHalfWidth)), VScale(up, -platformHalfDepth * 0.5f));
        VECTOR p3 = VAdd(VAdd(center, VScale(right, platformHalfWidth)), VScale(up, platformHalfDepth * 0.5f));
        VECTOR p4 = VAdd(VAdd(center, VScale(right, -platformHalfWidth)), VScale(up, platformHalfDepth * 0.5f));

        DrawLine3D(p1, p2, outline);
        DrawLine3D(p2, p3, outline);
        DrawLine3D(p3, p4, outline);
        DrawLine3D(p4, p1, outline);
    }
}

void JumpPad::Release()
{
    platformIndex = -1;
    collisionManager = nullptr;
    wasTouching = false;
}
