#include "BreakBlock.h"
#include <math.h>
#include <stdlib.h>

const float BreakBlock::GRAVITY = -0.5f;
const float BreakBlock::FRICTION = 0.85f;

void BreakBlock::Init(VECTOR startPos) {
    BaseBlock::Init(startPos);
    size = 10.0f;
}

void BreakBlock::OnHit(VECTOR playerPos) {
    if (!isAlive) return;

    isAlive = false;

    // プレイヤーから当たった方向の逆方向を計算
    VECTOR hitDir = VSub(pos, playerPos);
    hitDir.y = 0;
    hitDir = VNorm(hitDir);

    // 破片を12個生成
    for (int i = 0; i < 12; i++) {
        Debris d;
        d.pos = pos;
        d.size = 2.0f + (rand() % 3);
        d.isAlive = true;

        // 逆方向にランダムにばらける
        float spreadX = ((rand() % 100) - 50) / 50.0f;
        float spreadZ = ((rand() % 100) - 50) / 50.0f;
        float power = 5.0f + (rand() % 10);

        d.velocity.x = (hitDir.x + spreadX * 0.5f) * power;
        d.velocity.y = 5.0f + (rand() % 8);  // 上方向に飛ぶ
        d.velocity.z = (hitDir.z + spreadZ * 0.5f) * power;

        debrisList.push_back(d);
    }
}

void BreakBlock::Update() {
    for (auto& d : debrisList) {
        if (!d.isAlive) continue;

        // 重力
        d.velocity.y += GRAVITY;

        // 移動
        d.pos = VAdd(d.pos, d.velocity);

        // 着地したら摩擦で減速
        if (d.pos.y <= GROUND_Y) {
            d.pos.y = GROUND_Y;
            d.velocity.y = 0.0f;
            d.velocity.x *= FRICTION;
            d.velocity.z *= FRICTION;

            if (VSize(d.velocity) < 0.1f) {
                d.isAlive = false;
            }
        }
    }
}

void BreakBlock::Draw() {
    // ブロック本体(生きている間だけ描画)
    if (isAlive) {
        DrawCube3D(
            VGet(pos.x - size, pos.y, pos.z - size),
            VGet(pos.x + size, pos.y + size * 2, pos.z + size),
            GetColor(180, 120, 60),
            GetColor(180, 120, 60),
            TRUE
        );
    }

    // 破片
    for (auto& d : debrisList) {
        if (!d.isAlive) continue;
        DrawCube3D(
            VGet(d.pos.x - d.size, d.pos.y, d.pos.z - d.size),
            VGet(d.pos.x + d.size, d.pos.y + d.size * 2, d.pos.z + d.size),
            GetColor(150, 100, 50),
            GetColor(150, 100, 50),
            TRUE
        );
    }
}