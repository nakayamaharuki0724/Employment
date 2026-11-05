#pragma once
#include "DxLib.h"
#include <vector>

struct WallBlock 
{
    VECTOR pos;
    VECTOR velocity;
    bool isBroken;
    bool isActive;
};

class WallManager 
{
public:
    void Init(VECTOR centerPos, int rows, int cols);
    void Update(VECTOR playerPos, float gauge);
    void Draw();

private:
    std::vector<WallBlock> blocks;

    static const float BLOCK_SIZE;
    static const float GRAVITY;
    static const float FRICTION;
    static const float REQUIRED_GAUGE;
};