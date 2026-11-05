#include "FlyBlock.h"
#include <math.h>

const float FlyBlock::GRAVITY = -0.5f;
const float FlyBlock::FRICTION = 0.85f;

void FlyBlock::Init(VECTOR startPos)
{
    BaseBlock::Init(startPos);
    size = 10.0f;
    velocity = VGet(0, 0, 0);
    isFlying = false;
}

void FlyBlock::OnHit(VECTOR playerPos) 
{
    if (isFlying) return;

    // ƒvƒŒƒCƒ„[‚©‚ç“–‚½‚Á‚½•ûŒü‚Ì‹t•ûŒü‚É”ò‚Ô
    VECTOR hitDir = VSub(pos, playerPos);
    hitDir.y = 0;
    hitDir = VNorm(hitDir);

    velocity.x = hitDir.x * 20.0f;
    velocity.y = 10.0f;
    velocity.z = hitDir.z * 20.0f;
    isFlying = true;
}

void FlyBlock::Update() 
{
    if (!isFlying) return;

    velocity.y += GRAVITY;
    pos = VAdd(pos, velocity);

    if (pos.y <= GROUND_Y)
    {
        pos.y = GROUND_Y;
        velocity.y = 0.0f;
        velocity.x *= FRICTION;
        velocity.z *= FRICTION;

        if (VSize(velocity) < 0.1f) {
            isFlying = false;
            velocity = VGet(0, 0, 0);
        }
    }
}

void FlyBlock::Draw() 
{
    DrawCube3D(
        VGet(pos.x - size, pos.y, pos.z - size),
        VGet(pos.x + size, pos.y + size * 2, pos.z + size),
        GetColor(60, 120, 180),
        GetColor(60, 120, 180),
        TRUE
    );
}