#include "Player.h"
#include "../Map/Map.h"
#include <math.h>
#include <stdio.h>

const float Player::GRAVITY = -0.15f;
const float Player::JUMP_POWER = 3.54f;
const float Player::HIPDROP_SPEED = -40.0f;
const float Player::SHOCKWAVE_GAUGE_THRESHOLD = 60.0f;

void Player::Init()
{
    pos = VGet(0, 0.5f, 0);
    previousPos = pos;
    velocity = VGet(0, 0, 0);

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

    surfaceMovement.Init(0.5f, 3.0f);

    modelHandle = MV1LoadModel("Data/Player/Player.x");
    animIndex = -1;
    currentAnimNo = -1;
    animTime = 0.0f;

    if (modelHandle == -1)
    {
        printfDx("Player.x “Ç‚Ýž‚ÝŽ¸”s\n");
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

    if (VSize(direction) > 0.0f)
    {
        direction = VNorm(direction);
    }
    else
    {
        direction = VGet(0, 0, 1);
    }

    knockbackVelocity = VScale(direction, power);
    knockbackVelocity.y = 5.0f;

    isKnockedBack = true;
    isHipDropping = false;
    isGrounded = false;
    isDashing = false;

    velocityY = knockbackVelocity.y;

    surfaceMovement.Detach();
}

void Player::LaunchFromGimmick(VECTOR direction, float power)
{
    if (VSize(direction) <= 0.0f)
    {
        return;
    }

    direction = VNorm(direction);

    // ‰¡Œü‚«‚ÌƒMƒ~ƒbƒN‚Å‚à­‚µã‚É”ò‚Ô
    if (direction.y < 0.35f)
    {
        direction.y = 0.35f;
        direction = VNorm(direction);
    }

    knockbackVelocity = VScale(direction, power);

    isKnockedBack = true;
    isHipDropping = false;
    isGrounded = false;
    isDashing = false;

    velocityY = knockbackVelocity.y;
    speed = 0.0f;

    surfaceMovement.Detach();
}

void Player::LandOnGimmick(float height)
{
    pos.y = height;
    velocityY = 0.0f;
    knockbackVelocity = VGet(0, 0, 0);

    isKnockedBack = false;
    isGrounded = true;
    isHipDropping = false;

    surfaceMovement.Detach();

    if (modelHandle != -1)
    {
        MV1SetPosition(modelHandle, pos);
    }
}

void Player::UpdateKnockback(Map* map)
{
    knockbackVelocity.y += GRAVITY;

    pos.x += knockbackVelocity.x;
    pos.y += knockbackVelocity.y;
    pos.z += knockbackVelocity.z;

    float groundY = 0.0f;

    if (map->GetGroundHeight(pos, groundY) &&
        pos.y <= groundY &&
        knockbackVelocity.y <= 0.0f)
    {
        pos.y = groundY;
        knockbackVelocity = VGet(0, 0, 0);
        velocityY = 0.0f;

        isKnockedBack = false;
        isGrounded = surfaceMovement.Attach(pos, map->GetTerrainSurface());
        speed = 0.0f;

        ChangeAnim(3);
    }
    else if (VSize(knockbackVelocity) < 0.15f)
    {
        knockbackVelocity = VGet(0, 0, 0);
        isKnockedBack = false;
        isGrounded = false;
        velocityY = 0.0f;
    }
}

void Player::Update(float cameraYaw, Map* map)
{
    previousPos = pos;

    if (modelHandle == -1 || map == nullptr)
    {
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

        MV1SetPosition(modelHandle, pos);
        return;
    }

    VECTOR input = VGet(0, 0, 0);

    if (CheckHitKey(KEY_INPUT_W))
    {
        input.x -= sinf(cameraYaw);
        input.z -= cosf(cameraYaw);
    }

    if (CheckHitKey(KEY_INPUT_S))
    {
        input.x += sinf(cameraYaw);
        input.z += cosf(cameraYaw);
    }

    if (CheckHitKey(KEY_INPUT_A))
    {
        input.x += cosf(cameraYaw);
        input.z -= sinf(cameraYaw);
    }

    if (CheckHitKey(KEY_INPUT_D))
    {
        input.x -= cosf(cameraYaw);
        input.z += sinf(cameraYaw);
    }

    if (VSize(input) > 0.0f)
    {
        input = VNorm(input);
    }

    isDashing = CheckHitKey(KEY_INPUT_LSHIFT);

    if (isDashing && VSize(input) > 0.0f)
    {
        speedGauge += 0.8f;
    }
    else
    {
        speedGauge -= 0.5f;
    }

    if (speedGauge < 0.0f)
    {
        speedGauge = 0.0f;
    }

    if (speedGauge > maxGauge)
    {
        speedGauge = maxGauge;
    }

    float t = speedGauge / maxGauge;
    speed = 0.4f + t * t;

    velocity = VScale(input, speed);

    if (isGrounded)
    {
        if (!surfaceMovement.MoveAlongSurface(
            pos,
            input,
            speed,
            map->GetTerrainSurface()))
        {
            isGrounded = false;
        }
    }
    else
    {
        pos.x += velocity.x;
        pos.z += velocity.z;
    }

    if (isGrounded && CheckHitKey(KEY_INPUT_SPACE))
    {
        velocityY = JUMP_POWER;
        isGrounded = false;
        surfaceMovement.Detach();
    }

    if (!isGrounded &&
        !isHipDropping &&
        CheckHitKey(KEY_INPUT_J))
    {
        isHipDropping = true;
        velocityY = HIPDROP_SPEED;
        surfaceMovement.Detach();
    }

    if (!isGrounded && !isHipDropping)
    {
        velocityY += GRAVITY;
    }

    if (isHipDropping)
    {
        velocityY = HIPDROP_SPEED;
    }

    if (!isGrounded || isHipDropping)
    {
        pos.y += velocityY;
    }

    if (pos.y < -50.0f)
    {
        pos = VGet(0, 0.5f, 0);
        previousPos = pos;
        velocity = VGet(0, 0, 0);
        velocityY = 0.0f;
        speedGauge = 0.0f;

        isGrounded = true;
        isHipDropping = false;
        isKnockedBack = false;
        knockbackVelocity = VGet(0, 0, 0);

        isShockwaveActive = false;
        shockwaveRadius = 0.0f;

        surfaceMovement.Detach();
    }

    if (!isGrounded)
    {
        float groundY = 0.0f;

        if (map->GetGroundHeight(pos, groundY) &&
            pos.y <= groundY &&
            velocityY <= 0.0f)
        {
            pos.y = groundY;
            velocityY = 0.0f;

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

            isGrounded = surfaceMovement.Attach(pos, map->GetTerrainSurface());
        }
    }

    if (isShockwaveActive)
    {
        shockwaveRadius += 3.0f;

        if (shockwaveRadius >= shockwaveMaxRadius)
        {
            isShockwaveActive = false;
        }
    }

    float moveSpeed = VSize(velocity);

    if (!isGrounded)
    {
        if (moveSpeed > 1.25f)
        {
            ChangeAnim(0);
        }
        else
        {
            ChangeAnim(1);
        }
    }
    else
    {
        if (moveSpeed < 0.1f)
        {
            ChangeAnim(3);
        }
        else
        {
            ChangeAnim(2);
        }
    }

    if (animIndex >= 0)
    {
        float animSpeed;

        if (!isGrounded)
        {
            float jumpDuration = 2.0f * JUMP_POWER / -GRAVITY;
            float total = MV1GetAttachAnimTotalTime(modelHandle, animIndex);

            animSpeed = total / jumpDuration;

            if (currentAnimNo == 0)
            {
                animSpeed *= 0.3f;
            }
        }
        else
        {
            float maxSpeed = 1.4f;

            if (moveSpeed < 0.1f)
            {
                animSpeed = 0.3f;
            }
            else
            {
                animSpeed = 0.1f + (moveSpeed / maxSpeed) * 0.8f;
            }
        }

        animTime += animSpeed;

        float total = MV1GetAttachAnimTotalTime(modelHandle, animIndex);

        if (total > 0.0f && animTime >= total)
        {
            animTime = 0.0f;
        }

        MV1SetAttachAnimTime(modelHandle, animIndex, animTime);
    }

    if (moveSpeed > 0.1f)
    {
        VECTOR forward = surfaceMovement.GetForward();

        if (fabsf(forward.x) + fabsf(forward.z) > 0.001f)
        {
            facingAngle = atan2f(forward.x, forward.z) + 3.14159f;
        }
        else
        {
            facingAngle = atan2f(velocity.x, velocity.z) + 3.14159f;
        }
    }

    VECTOR normal = surfaceMovement.GetNormal();

    float pitch = atan2f(normal.z, normal.y);
    float roll = -atan2f(
        normal.x,
        sqrtf(normal.y * normal.y + normal.z * normal.z)
    );

    MV1SetRotationXYZ(modelHandle, VGet(pitch, facingAngle, roll));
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

        VECTOR previous = VAdd(
            shockwavePos,
            VGet(shockwaveRadius, 0.1f, 0)
        );

        for (int i = 1; i <= segments; i++)
        {
            float angle = (float)i / segments * 2.0f * 3.14159f;

            VECTOR current = VAdd(
                shockwavePos,
                VGet(
                    cosf(angle) * shockwaveRadius,
                    0.1f,
                    sinf(angle) * shockwaveRadius
                )
            );

            DrawLine3D(previous, current, GetColor(255, 200, 0));
            previous = current;
        }
    }

    SetUseZBuffer3D(FALSE);

    DrawBox(
        50, 50,
        50 + (int)(speedGauge * 2.0f),
        70,
        GetColor(255, 0, 0),
        TRUE
    );

    SetUseZBuffer3D(TRUE);

    DrawFormatString(
        50, 80,
        GetColor(255, 255, 255),
        "speed: %.2f  gauge: %.2f",
        speed,
        speedGauge
    );

    DrawFormatString(
        50, 100,
        GetColor(255, 255, 255),
        "posY: %.2f velY: %.2f grounded:%d hip:%d",
        pos.y,
        velocityY,
        isGrounded,
        isHipDropping
    );
}

VECTOR Player::GetPos() const
{
    return pos;
}