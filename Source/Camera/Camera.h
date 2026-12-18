#pragma once
#include "DxLib.h"

class Camera
{
public:
    void Init();
    void Update(VECTOR targetPos);

    void UpdateShuttleLoop(VECTOR targetPos, VECTOR loopCenter);

    float GetYaw() const { return yaw; }

private:
    VECTOR pos;
    VECTOR target;
    float yaw;
    float pitch;
    float distance;
};
