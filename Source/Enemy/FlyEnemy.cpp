#include "FlyEnemy.h"
#include <math.h>

void FlyEnemy::Init(VECTOR startPos)
{
    BaseEnemy::Init(startPos);

    modelHandle = -1;
    animIndex = -1;

    animTime = 0.0f;
    facingAngle = 0.0f;

    isDead = false;

    state = 0;

    floatTimer = 0.0f;
    chargeTimer = 0.0f;
    stuckTimer = 0.0f;
    recoverTimer = 0.0f;

    floatDuration = 150.0f;
    chargeDuration = 90.0f;
    stuckDuration = 90.0f;
    recoverDuration = 45.0f;

    orbitAngle = 0.0f;
    orbitRadius = 12.0f;
    orbitSpeed = 0.025f;
    floatHeight = 14.0f;

    recoverStartY = 0.0f;
    recoverTargetY = 14.0f;

    chargeDirection = VGet(0, 0, 0);

    diveSpeed = 2.2f;
    diveDistance = 0.0f;

    deathState = 0;
    deathTimer = 0.0f;

    hitRadius = 1.5f;
    detectionRadius = 80.0f;

    modelHandle = MV1LoadModel("Data/Enemy/prf_Ghost-polyart1.x");

    if (modelHandle == -1)
    {
        printfDx("prf_Ghost-polyart1.x 読み込み失敗\n");
        return;
    }

    MV1SetScale(modelHandle, VGet(0.03f, 0.03f, 0.03f));
    ChangeAnim("Anim_Ghost_walk");
}

void FlyEnemy::ChangeAnim(const char* animName)
{
    if (modelHandle == -1)
    {
        return;
    }

    int animNo = MV1GetAnimIndex(modelHandle, animName);

    if (animNo < 0)
    {
        printfDx("Ghostアニメーションが見つかりません: %s\n", animName);
        return;
    }

    if (animIndex != -1)
    {
        MV1DetachAnim(modelHandle, animIndex);
    }

    animIndex = MV1AttachAnim(modelHandle, animNo);

    animTime = 0.0f;
}

void FlyEnemy::UpdateAnimation()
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

void FlyEnemy::StartCharge()
{
    state = 1;
    chargeTimer = 0.0f;

    ChangeAnim("Anim_Ghost_Skill-hug_loop");
}

void FlyEnemy::StartDive()
{
    state = 2;
    diveDistance = 0.0f;

    if (VSize(chargeDirection) > 0.0f)
    {
        chargeDirection = VNorm(chargeDirection);
    }

    facingAngle = atan2f(chargeDirection.x, chargeDirection.z) + 3.14159f;

    MV1SetRotationXYZ(modelHandle, VGet(0, facingAngle, 0));

    ChangeAnim("anim_Ghost_Attack");
}

void FlyEnemy::StartStuck()
{
    state = 3;
    stuckTimer = 0.0f;

    ChangeAnim(
        "Anim_Ghost_Struggle"
    );

    pos.y = -1.5f;
}

void FlyEnemy::StartRecover()
{
    state = 5;
    recoverTimer = 0.0f;

    recoverStartY = pos.y;
    recoverTargetY = 14.0f;

    ChangeAnim(
        "Anim_Ghost_Stand"
    );
}

void FlyEnemy::UpdateFloat(VECTOR playerPos)
{
    floatTimer += 1.0f;
    orbitAngle += orbitSpeed;

    if (orbitAngle >= 6.28318f)
    {
        orbitAngle -= 6.28318f;
    }

    float bob =
        sinf(floatTimer * 0.06f) * 1.5f;

    pos.x =
        playerPos.x +
        cosf(orbitAngle) * orbitRadius;

    pos.z =
        playerPos.z +
        sinf(orbitAngle) * orbitRadius;

    pos.y =
        playerPos.y +
        floatHeight +
        bob;

    VECTOR toPlayer =
        VSub(playerPos, pos);

    toPlayer.y = 0.0f;

    if (VSize(toPlayer) > 0.0f)
    {
        VECTOR direction =
            VNorm(toPlayer);

        facingAngle =
            atan2f(
                direction.x,
                direction.z
            ) + 3.14159f;

        MV1SetRotationXYZ(
            modelHandle,
            VGet(0, facingAngle, 0)
        );
    }

    if (floatTimer >= floatDuration)
    {
        StartCharge();
    }
}

void FlyEnemy::UpdateCharge(VECTOR playerPos)
{
    chargeTimer += 1.0f;

    VECTOR toPlayer =
        VSub(playerPos, pos);

    toPlayer.y = 0.0f;

    if (VSize(toPlayer) > 0.0f)
    {
        VECTOR direction =
            VNorm(toPlayer);

        facingAngle =
            atan2f(
                direction.x,
                direction.z
            ) + 3.14159f;

        MV1SetRotationXYZ(
            modelHandle,
            VGet(0, facingAngle, 0)
        );
    }

    if (chargeTimer >= chargeDuration)
    {
        VECTOR direction =
            VSub(playerPos, pos);

        if (VSize(direction) > 0.0f)
        {
            chargeDirection =
                VNorm(direction);
        }
        else
        {
            chargeDirection =
                VGet(0, -1.0f, 0);
        }

        StartDive();
    }
}

void FlyEnemy::UpdateDive()
{
    pos.x +=
        chargeDirection.x *
        diveSpeed;

    pos.y +=
        chargeDirection.y *
        diveSpeed;

    pos.z +=
        chargeDirection.z *
        diveSpeed;

    diveDistance += diveSpeed;

    if (pos.y <= 0.0f)
    {
        StartStuck();
        return;
    }

    if (diveDistance >= 100.0f)
    {
        StartStuck();
    }
}

void FlyEnemy::UpdateStuck()
{
    stuckTimer += 1.0f;

    pos.y = -1.5f;

    if (stuckTimer >= stuckDuration)
    {
        StartRecover();
    }
}

void FlyEnemy::UpdateRecover(VECTOR playerPos)
{
    recoverTimer += 1.0f;

    float t =
        recoverTimer /
        recoverDuration;

    if (t > 1.0f)
    {
        t = 1.0f;
    }

    float smoothT =
        t * t *
        (3.0f - 2.0f * t);

    pos.y =
        recoverStartY +
        (recoverTargetY - recoverStartY) *
        smoothT;

    if (recoverTimer >= recoverDuration)
    {
        state = 0;

        floatTimer = 0.0f;
        orbitAngle += 3.14159f;

        ChangeAnim(
            "Anim_Ghost_walk"
        );
    }
}

void FlyEnemy::KnockbackAndDie(
    VECTOR direction,
    float power
)
{
    if (isDead)
    {
        return;
    }

    isDead = true;
    deathState = 1;
    deathTimer = 0.0f;

    ApplyKnockback(
        direction,
        power
    );

    ChangeAnim(
        "anim_Ghost_Die"
    );
}

void FlyEnemy::UpdateDeath()
{
    if (animIndex == -1)
    {
        return;
    }

    deathTimer += 1.0f;
    animTime += 1.0f;

    float total =
        MV1GetAttachAnimTotalTime(
            modelHandle,
            animIndex
        );

    if (total > 0.0f)
    {
        if (animTime >= total)
        {
            animTime = 0.0f;
        }

        MV1SetAttachAnimTime(
            modelHandle,
            animIndex,
            animTime
        );
    }

    if (deathTimer >= 60.0f)
    {
        deathState = 4;
    }
}

void FlyEnemy::Update(VECTOR playerPos)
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

        MV1SetPosition(
            modelHandle,
            pos
        );

        return;
    }

    if (state == 0)
    {
        UpdateFloat(playerPos);
    }
    else if (state == 1)
    {
        UpdateCharge(playerPos);
    }
    else if (state == 2)
    {
        UpdateDive();
    }
    else if (state == 3)
    {
        UpdateStuck();
    }
    else if (state == 4)
    {
        pos.x +=
            chargeDirection.x *
            diveSpeed;

        pos.y +=
            chargeDirection.y *
            diveSpeed;

        pos.z +=
            chargeDirection.z *
            diveSpeed;

        diveDistance += diveSpeed;

        if (pos.y <= 0.0f)
        {
            StartStuck();
        }
    }
    else if (state == 5)
    {
        UpdateRecover(playerPos);
    }

    UpdateAnimation();

    MV1SetPosition(
        modelHandle,
        pos
    );
}

void FlyEnemy::Draw()
{
    if (modelHandle == -1)
    {
        return;
    }

    if (deathState == 4)
    {
        return;
    }

    MV1SetPosition(
        modelHandle,
        pos
    );

    MV1DrawModel(
        modelHandle
    );
}