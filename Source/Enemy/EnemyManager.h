#pragma once
#include "Enemy.h"
#include "ChargeEnemy.h"
#include "FlyEnemy.h"
#include <vector>

class Player;

class EnemyManager
{
public:
    void Init();

    void Update(
        VECTOR playerPos,
        float playerSpeed,
        bool isDashing,
        bool isShockwaveActive,
        VECTOR shockwavePos,
        float shockwaveRadius,
        Player* player
    );

    void Draw();
    void Release();

private:
    std::vector<Enemy*> enemies;
    std::vector<ChargeEnemy*> chargeEnemies;
    std::vector<FlyEnemy*> flyEnemies;
};