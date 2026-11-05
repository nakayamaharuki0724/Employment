#pragma once
#include "BaseEnemy.h"

class FlyEnemy : public BaseEnemy
{
public:
    void Init(VECTOR startPos) override;
    void Update(VECTOR playerPos) override;
    void Draw() override;

    void KnockbackAndDie(VECTOR direction, float power);

    bool IsDead() const
    {
        return isDead;
    }

    bool IsDiving() const
    {
        return state == 2;
    }

    bool IsStuck() const
    {
        return state == 3;
    }

    void HitPlayer()
    {
        if (state == 2)
        {
            state = 4;
        }
    }

private:
    int modelHandle = -1;
    int animIndex = -1;

    float animTime = 0.0f;
    float facingAngle = 0.0f;

    bool isDead = false;

    int state = 0;

    float floatTimer = 0.0f;
    float chargeTimer = 0.0f;
    float stuckTimer = 0.0f;
    float recoverTimer = 0.0f;

    float floatDuration = 150.0f;
    float chargeDuration = 90.0f;
    float stuckDuration = 90.0f;
    float recoverDuration = 45.0f;

    float orbitAngle = 0.0f;
    float orbitRadius = 12.0f;
    float orbitSpeed = 0.025f;
    float floatHeight = 14.0f;

    float recoverStartY = 0.0f;
    float recoverTargetY = 14.0f;

    VECTOR chargeDirection = VGet(0.0f, 0.0f, 0.0f);

    float diveSpeed = 2.2f;
    float diveDistance = 0.0f;

    int deathState = 0;
    float deathTimer = 0.0f;

    void ChangeAnim(const char* animName);
    void UpdateAnimation();

    void StartCharge();
    void StartDive();
    void StartStuck();
    void StartRecover();

    void UpdateFloat(VECTOR playerPos);
    void UpdateCharge(VECTOR playerPos);
    void UpdateDive();
    void UpdateStuck();
    void UpdateRecover(VECTOR playerPos);

    void UpdateDeath();
};