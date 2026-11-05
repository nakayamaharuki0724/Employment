#pragma once
#include "DxLib.h"

class Player;

class Cannon
{
public:
    void Init(VECTOR center, VECTOR size, VECTOR direction, float launchPower = 20.0f);
    void Update(Player* player);
    void Draw();
    void Release();

private:
    VECTOR center = VGet(0, 0, 0);
    VECTOR size = VGet(4, 4, 6);
    VECTOR direction = VGet(0, 0, 1);
    float launchPower = 20.0f;
    bool isActive = false;
};
