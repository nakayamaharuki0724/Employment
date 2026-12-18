#pragma once
#include "DxLib.h"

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
    
    void EnterShuttleLoop(VECTOR center, float direction);
    void ExitShuttleLoop();
    bool GetIsInShuttleLoop() const { return isInShuttleLoop; }

private:
    VECTOR pos;
    VECTOR previousPos;
    VECTOR velocity;
    VECTOR airVelocity;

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

    void ChangeAnim(int animNo);
    void UpdateKnockback(Map* map);

	// シャトルループ関連の変数
    bool isInShuttleLoop;
    float shuttleLoopProgress;
    VECTOR shuttleLoopCenter;
    float shuttleLoopDirection;
    float shuttleLoopRadius;
    float shuttleLoopStartAngle;

    void UpdateShuttleLoop();
};