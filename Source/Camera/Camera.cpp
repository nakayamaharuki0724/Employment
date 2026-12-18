
#include "Camera.h"
#include <math.h>

void Camera::Init()
{
    pos = VGet(0, 5, -4);
    target = VGet(0, 2, 0);

    yaw = 3.14159f;
    pitch = 0.25f;
    distance = 8.0f;

    SetMouseDispFlag(FALSE);
    SetMousePoint(800, 450);
}

void Camera::Update(VECTOR targetPos)
{
    int mx, my;
    GetMousePoint(&mx, &my);

    const float sensitivity = 0.003f;

    yaw += (mx - 800) * sensitivity;
    pitch += (my - 450) * sensitivity;

    if (pitch < -0.5f) pitch = -0.5f;
    if (pitch > 0.9f) pitch = 0.9f;

    SetMousePoint(800, 450);

    target = targetPos;
    target.y += 2.0f;

    float camX = target.x + distance * cosf(pitch) * sinf(yaw);
    float camY = target.y + distance * sinf(pitch);
    float camZ = target.z + distance * cosf(pitch) * cosf(yaw);

    pos = VGet(camX, camY, camZ);

    SetCameraPositionAndTarget_UpVecY(pos, target);
}

void Camera::UpdateShuttleLoop(VECTOR targetPos, VECTOR loopCenter)
{
    target = targetPos;
    target.y += 2.0f;

    // ÉãÅ[ÉvÇâ°Ç©ÇÁå©ÇÈå≈íËéãì_
    pos = VGet(
        loopCenter.x,
        loopCenter.y + 5.0f,
        loopCenter.z - 35.0f
    );

    SetCameraPositionAndTarget_UpVecY(pos, target);
}
