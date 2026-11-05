#include "BaseBlock.h"

const float BaseBlock::GROUND_Y = 0.0f;

void BaseBlock::Init(VECTOR startPos)
{
    pos = startPos;
    size = 10.0f;
    isAlive = true;
}

void BaseBlock::Update() {}

VECTOR BaseBlock::GetPos() const
{
    return pos;
}