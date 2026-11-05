#include "Cannon.h"
#include "../Player/Player.h"

void Cannon::Init(VECTOR startCenter, VECTOR startSize, VECTOR startDirection, float power)
{
    center = startCenter;
    size = startSize;
    launchPower = power;
    direction = VSize(startDirection) > 0.0f ? VNorm(startDirection) : VGet(0, 0, 1);
    isActive = false;
}

void Cannon::Update(Player* player)
{
    if (player == nullptr) return;

    VECTOR p = player->GetPos();
    bool inside =
    p.x >= center.x - size.x * 0.5f && p.x <= center.x + size.x * 0.5f &&
    p.y >= center.y - size.y * 0.5f && p.y <= center.y + size.y * 0.5f &&
    p.z >= center.z - size.z * 0.5f && p.z <= center.z + size.z * 0.5f;

    if (inside && !isActive)
    {
        isActive = true;
        player->LaunchFromGimmick(direction, launchPower);
        printfDx("Cannon: ”­ËI\n");
    }

    if (!inside) isActive = false;
}

void Cannon::Draw()
{
    VECTOR minPos = VGet(center.x - size.x * 0.5f, center.y - size.y * 0.5f, center.z - size.z * 0.5f);

    VECTOR maxPos = VGet(center.x + size.x * 0.5f, center.y + size.y * 0.5f, center.z + size.z * 0.5f);

    // “–‚½‚è”»’è‚ğ‰©F‚¢” ‚Å‰Â‹‰»
    DrawCube3D(minPos, maxPos, GetColor(255, 255, 0), GetColor(255, 255, 0), TRUE);

    // ”­Ë•ûŒü
    VECTOR arrowEnd = VAdd(center, VScale(direction, 10.0f));
    DrawLine3D(center, arrowEnd, GetColor(255, 0, 0));
}

void Cannon::Release()
{
    isActive = false;
}
