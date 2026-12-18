#pragma once
#include "DxLib.h"

class Player;
class Camera;

class ShuttleLoop
{
public:
    void Init(VECTOR center);
    void Update(Player* player, Camera* camera);
    void Draw();

    bool IsActive() const
    {
        return isActive;
    }

private:
    VECTOR center;
    VECTOR areaMin;
    VECTOR areaMax;

    bool isActive;
    bool wasInside;
};
