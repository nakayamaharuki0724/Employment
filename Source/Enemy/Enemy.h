#pragma once
#include "BaseEnemy.h"

class Enemy : public BaseEnemy
{
public:
    void Init(VECTOR startPos) override;
    void Update(VECTOR playerPos) override;
    void Draw() override;

    void Die();

    void KnockbackAndDie(
        VECTOR direction,
        float power
    );

    bool IsDead() const
    {
        return isDead;
    }

    bool IsHit(
        VECTOR playerPos,
        float playerRadius
    ) const;

private:
    int modelHandle;
    int animIndex;

    float animTime;
    float facingAngle;

    bool isDead;
    bool isWalking;

    int idleAnimIndex;

    float idleTimer;
    float idleDuration;

    int deathState;
    float deathScale;

    void ChangeAnim(const char* animName);
    void UpdateAnimation();
    void ChangeIdleAnimation();
    void UpdateDeath();
};