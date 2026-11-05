#pragma once
#include "BaseEnemy.h"

class ChargeEnemy : public BaseEnemy
{
public:
    void Init(VECTOR startPos) override;
    void Update(VECTOR playerPos) override;
    void Draw() override;

    void KnockbackAndDie(
        VECTOR direction,
        float power
    );

    void StartCharge();

    bool IsDead() const
    {
        return isDead;
    }

private:
    int modelHandle;
    int animIndex;

    float animTime;
    float facingAngle;

    bool isDead;

    int state;

    float chargeTimer;
    float chargeDuration;

    VECTOR chargeDirection;
    float chargeSpeed;

    float previousDistance;

    int deathState;
    float deathScale;

    void ChangeAnim(const char* animName);
    void UpdateAnimation();
    void UpdateDeath();
    void StartRush();
};