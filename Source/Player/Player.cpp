#include "Player.h"
#include "../Map/Map.h"
#include <math.h>
#include <stdio.h>

const float Player::GRAVITY = -0.15f;
const float Player::JUMP_POWER = 2.50f;
const float Player::HIPDROP_SPEED = -40.0f;
const float Player::SHOCKWAVE_GAUGE_THRESHOLD = 60.0f;

namespace
{
    VECTOR NormalizeVector(VECTOR v)
    {
        float length = VSize(v);

        if (length <= 0.00001f)
        {
            return VGet(0, 0, 0);
        }

        return VScale(v, 1.0f / length);
    }

	// カメラの向きに応じて入力方向を変換する関数
    VECTOR GetCameraRelativeDirection(float cameraYaw, VECTOR input)
    {
        float forwardInput = -input.z;
        float leftInput = -input.x;

        VECTOR forward = VGet(-sinf(cameraYaw), 0.0f, -cosf(cameraYaw));
        VECTOR left = VGet(cosf(cameraYaw), 0.0f, -sinf(cameraYaw));
        VECTOR direction = VAdd(VScale(forward, forwardInput), VScale(left, leftInput));

        return NormalizeVector(direction);
    }
}

void Player::Init()
{
    pos = VGet(0, 0.5f, 0);
    previousPos = pos;
    velocity = VGet(0, 0, 0);
    airVelocity = VGet(0, 0, 0);

    speed = 0.0f;
    speedGauge = 0.0f;
    maxGauge = 100.0f;
    facingAngle = 0.0f;
    isDashing = false;

    velocityY = 0.0f;
    isGrounded = true;
    isHipDropping = false;

    isKnockedBack = false;
    knockbackVelocity = VGet(0, 0, 0);

    isShockwaveActive = false;
    shockwaveRadius = 0.0f;
    shockwaveMaxRadius = 60.0f;
    shockwavePos = VGet(0, 0, 0);

    modelHandle = MV1LoadModel("Data/Player/Player.x");
    animIndex = -1;
    currentAnimNo = -1;
    animTime = 0.0f;

    isInShuttleLoop = false;
    shuttleLoopProgress = 0.0f;
    shuttleLoopCenter = VGet(0, 0, 0);
    shuttleLoopDirection = 1.0f;
    shuttleLoopRadius = 8.0f;
    shuttleLoopStartAngle = 0.0f;

    if (modelHandle == -1)
    {
        printfDx("Player.x 読み込み失敗\n");
        return;
    }

    MV1SetScale(modelHandle, VGet(1.0f, 1.0f, 1.0f));
    currentAnimNo = 2;
    animIndex = MV1AttachAnim(modelHandle, currentAnimNo);
    MV1SetPosition(modelHandle, pos);
}

void Player::ChangeAnim(int animNo)
{
    if (modelHandle == -1 || currentAnimNo == animNo)
    {
        return;
    }

    if (animIndex >= 0)
    {
        MV1DetachAnim(modelHandle, animIndex);
    }

    animIndex = MV1AttachAnim(modelHandle, animNo);
    animTime = 0.0f;
    currentAnimNo = animNo;
}

void Player::ApplyKnockback(VECTOR direction, float power)
{
    if (isKnockedBack)
    {
        return;
    }

    direction.y = 0.0f;
    direction = NormalizeVector(direction);

    if (VSize(direction) <= 0.00001f)
    {
        direction = VGet(0, 0, 1);
    }

    knockbackVelocity = VScale(direction, power);
    knockbackVelocity.y = 5.0f;
    airVelocity = knockbackVelocity;
    isKnockedBack = true;
    isHipDropping = false;
    isGrounded = false;
    isDashing = false;
    velocityY = knockbackVelocity.y;
}

void Player::LaunchFromGimmick(VECTOR direction, float power)
{
    if (VSize(direction) <= 0.0f)
    {
        return;
    }

    direction = VNorm(direction);

    if (direction.y < 0.35f)
    {
        direction.y = 0.35f;
        direction = VNorm(direction);
    }

    knockbackVelocity = VScale(direction, power);
    airVelocity = knockbackVelocity;
    isKnockedBack = true;
    isHipDropping = false;
    isGrounded = false;
    isDashing = false;
    velocityY = knockbackVelocity.y;
    speed = 0.0f;
}

void Player::LandOnGimmick(float height)
{
    pos.y = height;
    velocityY = 0.0f;
    airVelocity = VGet(0, 0, 0);
    knockbackVelocity = VGet(0, 0, 0);
    isKnockedBack = false;
    isGrounded = true;
    isHipDropping = false;

    if (modelHandle != -1)
    {
        MV1SetPosition(modelHandle, pos);
    }
}

void Player::UpdateKnockback(Map* map)
{
    knockbackVelocity.y += GRAVITY;
    pos = VAdd(pos, knockbackVelocity);
    velocityY = knockbackVelocity.y;
    airVelocity = knockbackVelocity;

    float groundY;

    if (knockbackVelocity.y <= 0.0f && map->GetGroundHeight(pos, groundY) && pos.y <= groundY)
    {
        pos.y = groundY;
        knockbackVelocity = VGet(0, 0, 0);
        airVelocity = VGet(0, 0, 0);
        velocityY = 0.0f;
        isKnockedBack = false;
        isGrounded = true;
        isHipDropping = false;
        speed = 0.0f;
        ChangeAnim(3);
    }
    else if (VSize(knockbackVelocity) < 0.15f)
    {
        knockbackVelocity = VGet(0, 0, 0);
        airVelocity = VGet(0, 0, 0);
        velocityY = 0.0f;
        isKnockedBack = false;
        isGrounded = false;
    }

    airVelocity = knockbackVelocity;

    if (modelHandle != -1)
    {
        MV1SetPosition(modelHandle, pos);
    }
}

void Player::Update(float cameraYaw, Map* map)
{
    previousPos = pos;

    if (modelHandle == -1 || map == nullptr)
    {
        return;
    }

    if (isInShuttleLoop)
    {
        UpdateShuttleLoop();
        return;
    }

    if (isKnockedBack)
    {
        UpdateKnockback(map);

        if (isShockwaveActive)
        {
            shockwaveRadius += 3.0f;
            if (shockwaveRadius >= shockwaveMaxRadius)
            {
                isShockwaveActive = false;
            }
        }
        return;
    }

    VECTOR input = VGet(0, 0, 0);

    if (CheckHitKey(KEY_INPUT_W)) input.z -= 1.0f;
    if (CheckHitKey(KEY_INPUT_S)) input.z += 1.0f;
    if (CheckHitKey(KEY_INPUT_A)) input.x -= 1.0f;
    if (CheckHitKey(KEY_INPUT_D)) input.x += 1.0f;

    input = NormalizeVector(input);
    VECTOR moveDirection = GetCameraRelativeDirection(cameraYaw, input);

    isDashing = CheckHitKey(KEY_INPUT_LSHIFT);

    if (isDashing && VSize(input) > 0.0f) speedGauge += 0.8f;
    else speedGauge -= 0.5f;

    if (speedGauge < 0.0f) speedGauge = 0.0f;
    if (speedGauge > maxGauge) speedGauge = maxGauge;

    float t = speedGauge / maxGauge;
    speed = 0.4f + t * t;
    velocity = VScale(moveDirection, speed);

    if (isGrounded)
    {
        pos.x += velocity.x;
        pos.z += velocity.z;
        float groundY;

        if (map->GetGroundHeight(pos, groundY)) pos.y = groundY;
        else
        {
            isGrounded = false;
            airVelocity = VGet(0, 0, 0);
        }
    }

    if (isGrounded && CheckHitKey(KEY_INPUT_SPACE))
    {
        velocityY = JUMP_POWER;
        isGrounded = false;
        isHipDropping = false;
    }

    if (!isGrounded && !isHipDropping && CheckHitKey(KEY_INPUT_J))
    {
        isHipDropping = true;
        velocityY = HIPDROP_SPEED;
    }

    if (!isGrounded)
    {
        velocityY += GRAVITY;
        pos.x += velocity.x;
        pos.z += velocity.z;
        pos.y += velocityY;

        float groundY;

        if (velocityY <= 0.0f && map->GetGroundHeight(pos, groundY) && pos.y <= groundY)
        {
            pos.y = groundY;
            velocityY = 0.0f;
            isGrounded = true;

            if (isHipDropping)
            {
                if (speedGauge >= SHOCKWAVE_GAUGE_THRESHOLD)
                {
                    isShockwaveActive = true;
                    shockwaveRadius = 0.0f;
                    shockwavePos = pos;
                }
                isHipDropping = false;
            }
        }
    }

    velocity.y = velocityY;

    if (VSize(pos) > 1000.0f)
    {
        pos = VGet(0, 0.5f, 0);
        previousPos = pos;
        velocity = VGet(0, 0, 0);
        airVelocity = VGet(0, 0, 0);
        velocityY = 0.0f;
        speedGauge = 0.0f;
        isGrounded = true;
        isHipDropping = false;
        isKnockedBack = false;
        knockbackVelocity = VGet(0, 0, 0);
        isShockwaveActive = false;
        shockwaveRadius = 0.0f;
    }

    if (isShockwaveActive)
    {
        shockwaveRadius += 3.0f;
        if (shockwaveRadius >= shockwaveMaxRadius) isShockwaveActive = false;
    }

    float moveSpeed = VSize(velocity);

    if (!isGrounded)
    {
        if (moveSpeed > 1.25f) ChangeAnim(0);
        else ChangeAnim(1);
    }
    else
    {
        if (moveSpeed < 0.1f) ChangeAnim(3);
        else ChangeAnim(2);
    }

    if (animIndex >= 0)
    {
        float animSpeed;

        if (!isGrounded)
        {
            float jumpDuration = 2.0f * JUMP_POWER / -GRAVITY;
            float total = MV1GetAttachAnimTotalTime(modelHandle, animIndex);
            animSpeed = total / jumpDuration;
            if (currentAnimNo == 0) animSpeed *= 0.3f;
        }
        else
        {
            float maxSpeed = 1.4f;
            if (moveSpeed < 0.1f) animSpeed = 0.3f;
            else animSpeed = 0.1f + (moveSpeed / maxSpeed) * 0.8f;
        }

        animTime += animSpeed;
        float total = MV1GetAttachAnimTotalTime(modelHandle, animIndex);
        if (total > 0.0f && animTime >= total) animTime = 0.0f;
        MV1SetAttachAnimTime(modelHandle, animIndex, animTime);
    }

    if (VSize(moveDirection) > 0.001f)
    {
        facingAngle = atan2f(moveDirection.x, moveDirection.z) + DX_PI;
    }

    MV1SetRotationXYZ(modelHandle, VGet(0.0f, facingAngle, 0.0f));
    MV1SetPosition(modelHandle, pos);
}

void Player::Draw()
{
    if (modelHandle != -1)
    {
        MV1SetPosition(modelHandle, pos);
        MV1DrawModel(modelHandle);
    }

    if (isShockwaveActive)
    {
        const int segments = 32;
        VECTOR previous = VAdd(shockwavePos, VGet(shockwaveRadius, 0.1f, 0));

        for (int i = 1; i <= segments; i++)
        {
            float angle = (float)i / segments * 2.0f * DX_PI;
            VECTOR current = VAdd(
                shockwavePos,
                VGet(cosf(angle) * shockwaveRadius, 0.1f, sinf(angle) * shockwaveRadius)
            );
            DrawLine3D(previous, current, GetColor(255, 200, 0));
            previous = current;
        }
    }

    SetUseZBuffer3D(FALSE);
    DrawBox(50, 50, 50 + (int)(speedGauge * 2.0f), 70, GetColor(255, 0, 0), TRUE);
    SetUseZBuffer3D(TRUE);

    DrawFormatString(50, 80, GetColor(255, 255, 255), "speed: %.2f  gauge: %.2f", speed, speedGauge);
    DrawFormatString(50, 100, GetColor(255, 255, 255), "posY: %.2f velY: %.2f grounded:%d hip:%d", pos.y, velocityY, isGrounded, isHipDropping);
}

VECTOR Player::GetPos() const
{
    return pos;
}


void Player::EnterShuttleLoop(VECTOR center, float direction)
{
    if (isInShuttleLoop)
    {
        return;
    }

    isInShuttleLoop = true;
    shuttleLoopCenter = center;
    shuttleLoopDirection = direction >= 0.0f ? 1.0f : -1.0f;
    shuttleLoopRadius = 8.0f;

    shuttleLoopStartAngle = atan2f(
        pos.y - center.y,
        pos.x - center.x
    );

    shuttleLoopProgress = 0.0f;

    pos.x = center.x + cosf(shuttleLoopStartAngle) * shuttleLoopRadius;
    pos.y = center.y + sinf(shuttleLoopStartAngle) * shuttleLoopRadius;
    pos.z = center.z;

    isGrounded = false;
    isHipDropping = false;
    isDashing = false;
    velocity = VGet(0, 0, 0);
    velocityY = 0.0f;

    if (modelHandle != -1)
    {
        ChangeAnim(2);
        MV1SetPosition(modelHandle, pos);
    }
}


void Player::ExitShuttleLoop()
{
    isInShuttleLoop = false;
    shuttleLoopProgress = 0.0f;
    velocity = VGet(0, 0, 0);
    velocityY = 0.0f;
    isGrounded = false;
    isHipDropping = false;
    isDashing = false;

    if (modelHandle != -1)
    {
        MV1SetPosition(modelHandle, pos);
    }
}

// シャトルループ中のプレイヤーの位置とアニメーションを更新する
void Player::UpdateShuttleLoop()
{
    float input = 0.0f;

    if (CheckHitKey(KEY_INPUT_D)) input += 1.0f;
    if (CheckHitKey(KEY_INPUT_A)) input -= 1.0f;

    if (input == 0.0f)
    {
        return;
    }

    const float moveSpeed = 0.025f;

    // 実際の進行方向
    float moveDirection = input * shuttleLoopDirection;

    shuttleLoopProgress += moveDirection * moveSpeed;

    float angle = shuttleLoopStartAngle + shuttleLoopProgress;

    pos.x = shuttleLoopCenter.x + cosf(angle) * shuttleLoopRadius;
    pos.y = shuttleLoopCenter.y + sinf(angle) * shuttleLoopRadius;
    pos.z = shuttleLoopCenter.z;

    // 頭を円の中心方向へ向ける
    float rotationZ = angle + DX_PI * 0.5f;

    // 進行方向に応じて正面を反転
    float rotationY = -DX_PI * 0.5f;

    if (moveDirection < 0.0f)
    {
        rotationY += DX_PI;
    }

    MV1SetRotationXYZ(
        modelHandle,
        VGet(0.0f, rotationY, rotationZ)
    );

    if (currentAnimNo != 2)
    {
        ChangeAnim(2);
    }

    if (animIndex >= 0)
    {
        float total = MV1GetAttachAnimTotalTime(modelHandle, animIndex);

        if (total > 0.0f)
        {
            animTime += 0.8f;

            if (animTime >= total)
            {
                animTime = 0.0f;
            }

            MV1SetAttachAnimTime(modelHandle, animIndex, animTime);
        }
    }

    MV1SetPosition(modelHandle, pos);

    if (fabsf(shuttleLoopProgress) >= DX_PI * 2.0f)
    {
        ExitShuttleLoop();
    }
}
