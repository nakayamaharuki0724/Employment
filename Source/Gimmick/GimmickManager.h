#pragma once
#include "DxLib.h"
#include "JumpPad.h"
#include "Cannon.h"
#include "shuttleLoop.h"

class Player;
class Camera;
class CollisionManager;

class GimmickManager
{
public:
    void Init(CollisionManager* collisionManager);
    void Update(Player* player, Camera* camera);
    void Draw();
    void Release();

private:
    JumpPad groundPad;
    JumpPad wallPad;
    Cannon cannon;
    ShuttleLoop shuttleLoop;

    VECTOR shuttleLoopCenter;
};
