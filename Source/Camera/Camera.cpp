#include "Camera.h"
#include <math.h>

void Camera::Init() {
    pos = VGet(0, 20, 40);
    target = VGet(0, 0, 0);
    yaw = 3.14159f;
    pitch = 0.3f;
    distance = 4.0f;

    SetMouseDispFlag(FALSE);
    SetMousePoint(800, 450);
}

void Camera::Update(VECTOR targetPos) {
    target = targetPos;

    int mx, my;
    GetMousePoint(&mx, &my);

    float sensitivity = 0.003f;
    yaw += (mx - 800) * sensitivity;
    pitch += (my - 450) * sensitivity;

    if (pitch < -1.0f) pitch = -1.0f;
    if (pitch > 1.0f) pitch = 1.0f;

    SetMousePoint(800, 450);

    float camX = target.x + distance * cosf(pitch) * sinf(yaw);
    float camY = target.y + distance * sinf(pitch);
    float camZ = target.z + distance * cosf(pitch) * cosf(yaw);

    pos = VGet(camX, camY, camZ);

    SetCameraPositionAndTarget_UpVecY(pos, target);
}