#pragma once
#include "DxLib.h"
#include "SurfaceMovement.h"

class Map;

class Player
{
public:
    void Init();
    void Update(float cameraYaw, Map* map);
    void Draw();

    VECTOR GetPos() const;

    VECTOR GetPreviousPos() const
    {
        return previousPos;
    }

    float GetSpeed() const
    {
        return speed;
    }

    float GetSpeedGauge() const
    {
        return speedGauge;
    }

    bool GetIsDashing() const
    {
        return isDashing;
    }

    void AddPos(VECTOR offset)
    {
        pos.x += offset.x;
        pos.z += offset.z;
    }

    void ApplyKnockback(VECTOR direction, float power);
    void LaunchFromGimmick(VECTOR direction, float power);

    void LandOnGimmick(float height);

    bool GetIsKnockedBack() const
    {
        return isKnockedBack;
    }

    bool GetIsShockwaveActive() const
    {
        return isShockwaveActive;
    }

    float GetShockwaveRadius() const
    {
        return shockwaveRadius;
    }

    VECTOR GetShockwavePos() const
    {
        return shockwavePos;
    }

private:
    VECTOR pos;
    VECTOR previousPos;
    VECTOR velocity;

    float speed;
    float speedGauge;
    float maxGauge;
    float facingAngle;

    bool isDashing;

    float velocityY;
    bool isGrounded;
    bool isHipDropping;

    bool isKnockedBack;
    VECTOR knockbackVelocity;

    static const float GRAVITY;
    static const float JUMP_POWER;
    static const float HIPDROP_SPEED;
    static const float SHOCKWAVE_GAUGE_THRESHOLD;

    bool isShockwaveActive;
    float shockwaveRadius;
    float shockwaveMaxRadius;
    VECTOR shockwavePos;

    int modelHandle;
    int animIndex;
    int currentAnimNo;
    float animTime;

    SurfaceMovement surfaceMovement;

    void ChangeAnim(int animNo);
    void UpdateKnockback(Map* map);
};