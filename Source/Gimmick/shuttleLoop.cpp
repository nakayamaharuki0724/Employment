#include "shuttleLoop.h"
#include <math.h>
#include "../Player/Player.h"
#include "../Camera/Camera.h"

void ShuttleLoop::Init(VECTOR center)
{
    this->center = center;

    areaMin = VGet(
        center.x - 15.0f,
        center.y - 5.0f,
        center.z - 10.0f
    );

    areaMax = VGet(
        center.x + 15.0f,
        center.y + 20.0f,
        center.z + 10.0f
    );

    isActive = false;
    wasInside = false;
}

void ShuttleLoop::Update(Player* player, Camera* camera)
{
    if (player == nullptr)
    {
        isActive = false;
        wasInside = false;
        return;
    }

    VECTOR playerPos = player->GetPos();

    bool inside =
        playerPos.x >= areaMin.x &&
        playerPos.x <= areaMax.x &&
        playerPos.y >= areaMin.y &&
        playerPos.y <= areaMax.y &&
        playerPos.z >= areaMin.z &&
        playerPos.z <= areaMax.z;

    if (inside && !wasInside && !player->GetIsInShuttleLoop())
    {
        VECTOR movement = VSub(playerPos, player->GetPreviousPos());
        float direction = movement.x >= 0.0f ? 1.0f : -1.0f;

        player->EnterShuttleLoop(center, direction);
    }

    wasInside = inside;
    isActive = player->GetIsInShuttleLoop();
}

void ShuttleLoop::Draw()
{
    int color = GetColor(0, 255, 255);

    VECTOR p[8];

    p[0] = VGet(areaMin.x, areaMin.y, areaMin.z);
    p[1] = VGet(areaMax.x, areaMin.y, areaMin.z);
    p[2] = VGet(areaMax.x, areaMax.y, areaMin.z);
    p[3] = VGet(areaMin.x, areaMax.y, areaMin.z);

    p[4] = VGet(areaMin.x, areaMin.y, areaMax.z);
    p[5] = VGet(areaMax.x, areaMin.y, areaMax.z);
    p[6] = VGet(areaMax.x, areaMax.y, areaMax.z);
    p[7] = VGet(areaMin.x, areaMax.y, areaMax.z);

    DrawLine3D(p[0], p[1], color);
    DrawLine3D(p[1], p[2], color);
    DrawLine3D(p[2], p[3], color);
    DrawLine3D(p[3], p[0], color);

    DrawLine3D(p[4], p[5], color);
    DrawLine3D(p[5], p[6], color);
    DrawLine3D(p[6], p[7], color);
    DrawLine3D(p[7], p[4], color);

    DrawLine3D(p[0], p[4], color);
    DrawLine3D(p[1], p[5], color);
    DrawLine3D(p[2], p[6], color);
    DrawLine3D(p[3], p[7], color);
}