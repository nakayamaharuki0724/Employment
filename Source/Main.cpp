
#include "DxLib.h"
#include "Player/Player.h"
#include "Camera/Camera.h"
#include "Map/Map.h"
#include "Enemy/EnemyManager.h"
#include "Player/CollisionManager.h"
#include "Gimmick/GimmickManager.h"

#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 900

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd)
{
    ChangeWindowMode(TRUE);
    SetBackgroundColor(135, 200, 255);
    SetGraphMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32);

    if (DxLib_Init() == -1) return -1;

    SetDrawScreen(DX_SCREEN_BACK);
    SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);
    SetUseLighting(TRUE);
    SetUseBackCulling(FALSE);
    SetCameraNearFar(1.0f, 2000.0f);

    Player player;
    player.Init();

    Camera camera;
    camera.Init();

    Map map;
    map.Init();

    EnemyManager enemyManager;
    enemyManager.Init();

    CollisionManager collisionManager;
    collisionManager.Init();

    GimmickManager gimmickManager;
    gimmickManager.Init(&collisionManager);

    while (ProcessMessage() >= 0)
    {
        Sleep(1);
        ClearDrawScreen();

        if (CheckHitKey(KEY_INPUT_ESCAPE)) break;

        player.Update(camera.GetYaw(), &map);

        gimmickManager.Update(&player, &camera);

        map.Update();

        enemyManager.Update(
            player.GetPos(),
            player.GetSpeed(),
            player.GetIsDashing(),
            player.GetIsShockwaveActive(),
            player.GetShockwavePos(),
            player.GetShockwaveRadius(),
            &player
        );

        map.Draw();
        gimmickManager.Draw();
        enemyManager.Draw();
        player.Draw();

        ScreenFlip();
    }

    gimmickManager.Release();
    enemyManager.Release();
    map.Release();

    collisionManager.Clear();

    DxLib_End();
    return 0;
}
