#include "WallManager.h"
#include <stdlib.h>

const float WallManager::BLOCK_SIZE = 10.0f;
const float WallManager::GRAVITY = -0.3f;
const float WallManager::FRICTION = 0.85f;
const float WallManager::REQUIRED_GAUGE = 50.0f;

void WallManager::Init(VECTOR centerPos, int rows, int cols) 
{
    blocks.clear();

    float startX = centerPos.x - (cols * BLOCK_SIZE) / 2.0f;
    float startY = centerPos.y;
    float startZ = centerPos.z;

    for (int y = 0; y < rows; y++) 
    {
        for (int x = 0; x < cols; x++) 
        {
            WallBlock b;
            b.pos = VGet(startX + x * BLOCK_SIZE, startY + y * BLOCK_SIZE, startZ);
            b.velocity = VGet(0, 0, 0);
            b.isBroken = false;
            b.isActive = true;
            blocks.push_back(b);
        }
    }
}

void WallManager::Update(VECTOR playerPos, float gauge)
{
    for (auto& b : blocks)
    {
        if (!b.isActive) continue;

        if (!b.isBroken) 
        {
            // 当たり判定
            float dist = VSize(VSub(playerPos, b.pos));
            if (dist < BLOCK_SIZE && gauge >= REQUIRED_GAUGE) 
            {
                b.isBroken = true;

                // プレイヤーから当たった方向の逆に吹き飛ぶ
                VECTOR hitDir = VSub(b.pos, playerPos);
                hitDir.y = 0;
                if (VSize(hitDir) > 0) hitDir = VNorm(hitDir);

                float spreadX = ((rand() % 100) - 50) / 50.0f;
                float spreadZ = ((rand() % 100) - 50) / 50.0f;
                float power = 3.0f + (rand() % 5);

                b.velocity.x = (hitDir.x + spreadX * 0.5f) * power;
                b.velocity.y = 3.0f + (rand() % 5);
                b.velocity.z = (hitDir.z + spreadZ * 0.5f) * power;
            }
        }
        else 
        {
            // 重力
            b.velocity.y += GRAVITY;
            b.pos = VAdd(b.pos, b.velocity);

            // 着地したら摩擦で減速
            if (b.pos.y <= 0.0f)
            {
                b.pos.y = 0.0f;
                b.velocity.y = 0.0f;
                b.velocity.x *= FRICTION;
                b.velocity.z *= FRICTION;

                if (VSize(b.velocity) < 0.1f)
                {
                    b.isActive = false;
                }
            }
        }
    }
}

void WallManager::Draw() 
{
    for (const auto& b : blocks)
    {
        if (!b.isActive) continue;

        unsigned int color = b.isBroken
            ? GetColor(150, 150, 150)
            : GetColor(200, 100, 50);

        DrawCube3D
        (
            VSub(b.pos, VGet(BLOCK_SIZE / 2, BLOCK_SIZE / 2, BLOCK_SIZE / 2)),
            VAdd(b.pos, VGet(BLOCK_SIZE / 2, BLOCK_SIZE / 2, BLOCK_SIZE / 2)),
            color, color, TRUE
        );
    }
}