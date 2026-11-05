#pragma once
#include "DxLib.h"

class BaseEnemy {
public:
    virtual void Init(VECTOR startPos);
    virtual void Update(VECTOR playerPos);
    virtual void Draw() = 0;
    VECTOR GetPos() const;
    bool IsKnockedBack() const { return isKnockedBack; }
    float GetHitRadius() const { return hitRadius; }
    void ApplyKnockback(VECTOR direction, float power);

protected:
    VECTOR pos;
    VECTOR knockbackVelocity;
    bool isKnockedBack;
    float hitRadius;
    float chaseSpeed;       // ’Ç”ö‘¬“x
    float detectionRadius;  // ’Ç”ö‚ðŠJŽn‚·‚é‹——£

    static const float GROUND_Y;
    static const float FRICTION;
};