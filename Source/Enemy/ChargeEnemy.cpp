#include "ChargeEnemy.h"
#include <math.h>

void ChargeEnemy::Init(VECTOR startPos)
{
    BaseEnemy::Init(startPos);

    modelHandle = -1;
    animIndex = -1;

    animTime = 0.0f;
    facingAngle = 0.0f;

    isDead = false;

    state = 0;

    chargeTimer = 0.0f;
    chargeDuration = 120.0f;

    chargeDirection = VGet(0, 0, 0);

    chargeSpeed = 2.5f;

    previousDistance = 9999.0f;

    deathState = 0;
    deathScale = 1.0f;

    hitRadius = 1.0f;
    detectionRadius = 80.0f;

    modelHandle = MV1LoadModel("Data/Enemy/prf_Rabbit-polyart2.x");

    if (modelHandle == -1)
    {
        printfDx("prf_Rabbit-polyart2.x 読み込み失敗\n");

        return;
    }

    MV1SetScale(modelHandle, VGet( 0.03f, 0.03f, 0.03f));

    ChangeAnim("Anim_rabbit_stand");
}

void ChargeEnemy::ChangeAnim(const char* animName)
{
    if (modelHandle == -1)
    {
        return;
    }

    int animNo = MV1GetAnimIndex(modelHandle, animName);

    if (animNo < 0)
    {
        printfDx("アニメーションが見つかりません: %s\n", animName);

        return;
    }

    if (animIndex != -1)
    {
        MV1DetachAnim(modelHandle, animIndex);
    }

    animIndex = MV1AttachAnim(modelHandle, animNo);

    animTime = 0.0f;
}

void ChargeEnemy::StartCharge()
{
    state = 1;
    chargeTimer = 0.0f;

    ChangeAnim("Anim_rabbit_walk_injured");
}

void ChargeEnemy::StartRush()
{
    state = 2;

    if (VSize(chargeDirection) > 0.0f)
    {
        chargeDirection = VNorm(chargeDirection);
    }

    facingAngle = atan2f(chargeDirection.x, chargeDirection.z) + 3.14159f;

    MV1SetRotationXYZ(modelHandle, VGet(0, facingAngle, 0));

    ChangeAnim( "Anim_rabbit_walk");
}

void ChargeEnemy::UpdateAnimation()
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
    }

    MV1SetAttachAnimTime(modelHandle, animIndex, animTime);
}

void ChargeEnemy::KnockbackAndDie(VECTOR direction, float power)
{
    if (isDead)
    {
        return;
    }

    isDead = true;

    deathState = 1;
    deathScale = 1.0f;

    ApplyKnockback(direction, power);

    ChangeAnim("Anim_rabbit_dieA");
}

void ChargeEnemy::UpdateDeath()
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
            deathState = 2;
            animTime = 0.0f;
        }

        MV1SetAttachAnimTime(modelHandle, animIndex, animTime);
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

        float scale = 0.03f * deathScale;

        MV1SetScale(modelHandle, VGet(scale, scale, scale));
    }
}

void ChargeEnemy::Update(VECTOR playerPos)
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

        MV1SetPosition(modelHandle, pos);

        return;
    }

    VECTOR toPlayer = VSub(playerPos, pos);

    toPlayer.y = 0.0f;

    float distance = VSize(toPlayer);

    if (state == 0)
    {
        if (distance < detectionRadius)
        {
            StartCharge();
        }
    }
    else if (state == 1)
    {
        chargeTimer += 1.0f;

        if (distance > 0.0f)
        {
            VECTOR direction = VNorm(toPlayer);

            facingAngle = atan2f(direction.x, direction.z) + 3.14159f;

            MV1SetRotationXYZ(modelHandle, VGet(0, facingAngle,0));
        }

        if (chargeTimer >= chargeDuration)
        {
            if (distance > 0.0f)
            {
                chargeDirection = VNorm(toPlayer);
            }
            else
            {
                chargeDirection = VGet(0, 0, 1);
            }

            previousDistance = distance;

            StartRush();
        }
    }
    else if (state == 2)
    {
        pos.x += chargeDirection.x * chargeSpeed;
        pos.z += chargeDirection.z * chargeSpeed;

        VECTOR currentDifference = VSub(playerPos, pos);

        currentDifference.y = 0.0f;

        float currentDistance = VSize(currentDifference);

        if (currentDistance > previousDistance)
        {
            StartCharge();
        }

        previousDistance = currentDistance;
    }

    UpdateAnimation();

    MV1SetPosition(modelHandle, pos);
}

void ChargeEnemy::Draw()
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