#include "BaseEnemy.h"
#include <math.h>

const float BaseEnemy::GROUND_Y = 0.0f;
const float BaseEnemy::FRICTION = 0.85f;

void BaseEnemy::Init(VECTOR startPos)
{
    pos = startPos;
    knockbackVelocity = VGet(0, 0, 0);
    isKnockedBack = false;

    hitRadius = 8.0f;
    chaseSpeed = 1.0f;
    detectionRadius = 80.0f;
}

void BaseEnemy::Update(VECTOR playerPos)
{
    if (isKnockedBack)
    {
        knockbackVelocity.y -= 0.8f;

        pos = VAdd(pos, knockbackVelocity);

        if (pos.y <= GROUND_Y)
        {
            pos.y = GROUND_Y;

            knockbackVelocity.y = 0.0f;

            knockbackVelocity.x *= FRICTION;
            knockbackVelocity.z *= FRICTION;

            if (VSize(knockbackVelocity) < 0.1f)
            {
                isKnockedBack = false;
                knockbackVelocity = VGet(0, 0, 0);
            }
        }
    }
    else
    {
        VECTOR toPlayer = VSub(playerPos, pos);

        toPlayer.y = 0;

        float dist = VSize(toPlayer);

        if (dist > 0 && dist < detectionRadius)
        {
            VECTOR dir = VNorm(toPlayer);

            pos.x += dir.x * chaseSpeed;
            pos.z += dir.z * chaseSpeed;
        }
    }
}

void BaseEnemy::ApplyKnockback(VECTOR direction, float power)
{
    VECTOR dir = VNorm(direction);

    knockbackVelocity.x = dir.x * power;
    knockbackVelocity.z = dir.z * power;
    knockbackVelocity.y = 4.0f;

    isKnockedBack = true;
}

VECTOR BaseEnemy::GetPos() const
{
    return pos;
}