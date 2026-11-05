#pragma once
#include "BaseBlock.h"

class FlyBlock : public BaseBlock
{
public:
    void Init(VECTOR startPos);
    void Update();
    void Draw();
    void OnHit(VECTOR playerPos);

private:
    VECTOR velocity;
    bool isFlying;
    static const float GRAVITY;
    static const float FRICTION;
};