#pragma once
#include "DxLib.h"

class BaseBlock
{
public:
    virtual void Init(VECTOR startPos);
    virtual void Update();
    virtual void Draw() = 0;
    virtual void OnHit(VECTOR playerPos) = 0;
    VECTOR GetPos() const;
    float GetSize() const { return size; }
    bool IsAlive() const { return isAlive; }

protected:
    VECTOR pos;
    float size;
    bool isAlive;

    static const float GROUND_Y;
};