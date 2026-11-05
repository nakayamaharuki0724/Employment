#include "EnemyManager.h"
#include "../Player/Player.h"
#include <math.h>

//‰¼“G”z’u
void EnemyManager::Init()
{
    /*Enemy* enemy1 = new Enemy();
    enemy1->Init(VGet(10, 0, 20));
    enemies.push_back(enemy1);

    Enemy* enemy2 = new Enemy();
    enemy2->Init(VGet(-20, 0, 40));
    enemies.push_back(enemy2);

    Enemy* enemy3 = new Enemy();
    enemy3->Init(VGet(30, 0, 60));
    enemies.push_back(enemy3);

    ChargeEnemy* chargeEnemy = new ChargeEnemy();
    chargeEnemy->Init(VGet(0, 0, 80));
    chargeEnemies.push_back(chargeEnemy);
    */

    FlyEnemy* flyEnemy = new FlyEnemy();
    flyEnemy->Init(VGet(0, 15, 120));
    flyEnemies.push_back(flyEnemy);
}

// ƒAƒjƒ[ƒVƒ‡ƒ“XV‚µ‚½‚è‹——£ŒvŽZ‚µ‚½‚èFX
void EnemyManager::Update(VECTOR playerPos, float playerSpeed, bool isDashing, bool isShockwaveActive, VECTOR shockwavePos, float shockwaveRadius, Player* player)
{
    // ŽG‹›“G
    for (Enemy* enemy : enemies)
    {
        enemy->Update(playerPos);

        if (enemy->IsDead())
        {
            continue;
        }

        VECTOR enemyPos = enemy->GetPos();
        VECTOR difference = VSub(playerPos, enemyPos);
        difference.y = 0.0f;
        float distance = VSize(difference);

        if (isDashing && playerSpeed >= 1.25f && distance <= enemy->GetHitRadius() + 1.0f)
        {
            enemy->KnockbackAndDie(VSub(enemyPos, playerPos), 1.5f);
            continue;
        }

        if (isShockwaveActive && distance <= shockwaveRadius)
        {
            enemy->KnockbackAndDie(VSub(enemyPos, shockwavePos), 1.5f);
        }
    }

    //“Ëi‚µ‚Ä‚­‚é“G
    for (ChargeEnemy* enemy : chargeEnemies)
    {
        enemy->Update(playerPos);

        if (enemy->IsDead())
        {
            continue;
        }

        VECTOR enemyPos = enemy->GetPos();
        VECTOR difference = VSub(playerPos, enemyPos);
        difference.y = 0.0f;

        float distance = VSize(difference);

        if (isDashing && playerSpeed >= 1.25f && distance <= enemy->GetHitRadius() + 1.0f)
        {
            enemy->KnockbackAndDie(VSub(enemyPos, playerPos), 1.5f);
            continue;
        }

        if (isShockwaveActive && distance <= shockwaveRadius)
        {
            enemy->KnockbackAndDie(VSub(enemyPos, shockwavePos), 1.5f);
            continue;
        }

        if (distance <= enemy->GetHitRadius() + 1.0f && !enemy->IsKnockedBack())
        {
            if (player != nullptr)
            {
                VECTOR knockbackDirection = VSub(playerPos, enemyPos);
                knockbackDirection.y = 0.0f;

                player->ApplyKnockback(knockbackDirection, 1.5f);
                enemy->StartCharge();
            }
        }
    }

    // ”ò‚ñ‚Å‚é“G
    for (FlyEnemy* enemy : flyEnemies)
    {
        enemy->Update(playerPos);

        if (enemy->IsDead())
        {
            continue;
        }

        VECTOR enemyPos = enemy->GetPos();
        VECTOR difference = VSub(playerPos, enemyPos);
        float distance = VSize(difference);

        if (isDashing && playerSpeed >= 1.25f && distance <= enemy->GetHitRadius() + 1.0f)
        {
            enemy->KnockbackAndDie(VSub(enemyPos, playerPos), 1.5f);
            continue;
        }

        if (isShockwaveActive && distance <= shockwaveRadius)
        {
            enemy->KnockbackAndDie(VSub(enemyPos, shockwavePos), 1.5f);
            continue;
        }

        if (enemy->IsDiving() && distance <= enemy->GetHitRadius() + 1.0f)
        {
            if (player != nullptr)
            {
                VECTOR knockbackDirection = VSub(playerPos, enemyPos);
                player->ApplyKnockback(knockbackDirection, 1.5f);
            }

            enemy->HitPlayer();
        }
    }
}

void EnemyManager::Draw()
{
    for (Enemy* enemy : enemies)
    {
        enemy->Draw();
    }

    for (ChargeEnemy* enemy : chargeEnemies)
    {
        enemy->Draw();
    }

    for (FlyEnemy* enemy : flyEnemies)
    {
        enemy->Draw();
    }
}

void EnemyManager::Release()
{
    for (Enemy* enemy : enemies)
    {
        delete enemy;
    }
    enemies.clear();

    for (ChargeEnemy* enemy : chargeEnemies)
    {
        delete enemy;
    }
    chargeEnemies.clear();

    for (FlyEnemy* enemy : flyEnemies)
    {
        delete enemy;
    }
    flyEnemies.clear();
}