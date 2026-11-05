#include "Enemy.h"
#include <math.h>

void Enemy::Init(VECTOR startPos)
{
    BaseEnemy::Init(startPos);

    modelHandle = -1;
    animIndex = -1;

    animTime = 0.0f;
    facingAngle = 0.0f;

    isDead = false;
    isWalking = false;

    idleAnimIndex = 0;

    idleTimer = 0.0f;
    idleDuration = 3.0f;

    deathState = 0;
    deathScale = 1.0f;

    hitRadius = 1.0f;
    chaseSpeed = 0.25f;
    detectionRadius = 80.0f;

    modelHandle = MV1LoadModel("Data/Enemy/Rabbit-polyart3.x");

    if (modelHandle == -1)
    {
        printfDx("Rabbit-polyart3.x 読み込み失敗\n");

        return;
    }

    MV1SetScale(modelHandle, VGet(0.03f, 0.03f, 0.03f));

    ChangeIdleAnimation();
}

void Enemy::ChangeAnim(const char* animName)
{
    if (modelHandle == -1)
    {
        return;
    }

    int animNo = MV1GetAnimIndex( modelHandle, animName);

    if (animNo < 0)
    {
        printfDx("アニメーションが見つかりません: %s\n", animName);

        return;
    }

    if (animIndex != -1)
    {
        MV1DetachAnim( modelHandle, animIndex);
    }

    animIndex = MV1AttachAnim(modelHandle, animNo);

    animTime = 0.0f;
}

void Enemy::ChangeIdleAnimation()
{
    const char* idleAnimations[] =
    {
        "Anim_rabbit_idleA",
        "Anim_rabbit_idleB",
        "Anim_rabbit_idleC"
    };

    ChangeAnim(idleAnimations[idleAnimIndex]);

    idleAnimIndex++;

    if (idleAnimIndex >= 3)
    {
        idleAnimIndex = 0;
    }

    idleTimer = 0.0f;
}

void Enemy::Die()
{
    if (isDead)
    {
        return;
    }

    isDead = true;
    isWalking = false;

    deathState = 1;
    deathScale = 1.0f;

    ChangeAnim("Anim_rabbit_dieA");
}

void Enemy::KnockbackAndDie(VECTOR direction, float power)
{
    if (isDead)
    {
        return;
    }

    isDead = true;
    isWalking = false;

    deathState = 1;
    deathScale = 1.0f;

    ApplyKnockback( direction, power);

    ChangeAnim("Anim_rabbit_dieA");
}

bool Enemy::IsHit( VECTOR playerPos, float playerRadius) const
{
    if (isDead)
    {
        return false;
    }

    VECTOR difference = VSub(playerPos, pos);

    difference.y = 0.0f;

    float distance = VSize(difference);

    return distance <= hitRadius + playerRadius;
}

void Enemy::UpdateAnimation()
{
    if (animIndex == -1)
    {
        return;
    }

    animTime += 1.0f;

    float total = MV1GetAttachAnimTotalTime(modelHandle, animIndex);

    if (total <= 0.0f)
    {
        return;
    }

    if (animTime >= total)
    {
        animTime = 0.0f;

        if (!isWalking && !isDead)
        {
            ChangeIdleAnimation();
            return;
        }
    }

    MV1SetAttachAnimTime(modelHandle, animIndex, animTime);
}

void Enemy::UpdateDeath()
{
    if (animIndex == -1)
    {
        return;
    }

    float total = MV1GetAttachAnimTotalTime(modelHandle, animIndex);

    if (deathState == 1)
    {
        animTime += 1.0f;

        if (total > 0.0f && animTime >= total)
        {
            ChangeAnim("Anim_rabbit_died");

            deathState = 2;
        }

        MV1SetAttachAnimTime( modelHandle, animIndex, animTime
        );
    }
    else if (deathState == 2)
    {
        animTime += 1.0f;

        if (total > 0.0f && animTime >= total)
        {
            animTime = 0.0f;
        }

        MV1SetAttachAnimTime(modelHandle, animIndex, animTime);

        deathScale -= 0.02f;

        if (deathScale <= 0.0f)
        {
            deathScale = 0.0f;
            deathState = 3;
        }

        float scale = 0.1f * deathScale;

        MV1SetScale(modelHandle, VGet(scale, scale, scale));
    }
}

void Enemy::Update(VECTOR playerPos)
{
    if (modelHandle == -1)
    {
        return;
    }

    if (isDead)
    {
        if (isKnockedBack)
        {
            BaseEnemy::Update(playerPos);
        }

        UpdateDeath();

        MV1SetPosition( modelHandle, pos);

        return;
    }

    BaseEnemy::Update( playerPos);

    VECTOR toPlayer = VSub(playerPos, pos);

    toPlayer.y = 0.0f;
    float distance = VSize(toPlayer);
    bool shouldWalk = distance > 0.01f && distance < detectionRadius;

    if (shouldWalk)
    {
        if (!isWalking)
        {
            isWalking = true;
            ChangeAnim("Anim_rabbit_walk");
        }

        facingAngle = atan2f( toPlayer.x, toPlayer.z) + 3.14159f;

        MV1SetRotationXYZ(modelHandle, VGet(0, facingAngle, 0));
    }
    else
    {
        if (isWalking)
        {
            isWalking = false;
            ChangeIdleAnimation();
        }

        idleTimer += 1.0f;

        if (idleTimer >= idleDuration * 60.0f)
        {
            ChangeIdleAnimation();
        }
    }

    UpdateAnimation();
    MV1SetPosition(modelHandle, pos);
}

void Enemy::Draw()
{
    if (modelHandle == -1)
    {
        return;
    }

    if (deathState == 3)
    {
        return;
    }

    MV1SetPosition(modelHandle, pos);
    MV1DrawModel(modelHandle);
}