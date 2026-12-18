#include "GimmickManager.h"
#include "../Player/Player.h"
#include "../Player/CollisionManager.h"
#include "../Camera/Camera.h"

void GimmickManager::Init(CollisionManager* collisionManager)
{
    groundPad.Init(VGet(0, 0, 20), VGet(0, 1, 0), collisionManager);
    wallPad.Init(VGet(10, 0, 30), VGet(-1, 0, 0), collisionManager);
    cannon.Init(VGet(20, 3, 20), VGet(8, 8, 8), VGet(0, 1, 1), 20.0f);

    shuttleLoopCenter = VGet(0, 8, -15);
    shuttleLoop.Init(shuttleLoopCenter);
}

void GimmickManager::Update(Player* player, Camera* camera)
{
    if (player == nullptr)
    {
        return;
    }

    groundPad.Update(player);
    wallPad.Update(player);
    cannon.Update(player);

    shuttleLoop.Update(player, camera);

    if (camera != nullptr)
    {
        if (player->GetIsInShuttleLoop())
        {
            camera->UpdateShuttleLoop(player->GetPos(), shuttleLoopCenter);
        }
        else
        {
            camera->Update(player->GetPos());
        }
    }
}

void GimmickManager::Draw()
{
    groundPad.Draw();
    wallPad.Draw();
    cannon.Draw();
    shuttleLoop.Draw();
}

void GimmickManager::Release()
{
    groundPad.Release();
    wallPad.Release();
    cannon.Release();
}