#pragma once
#include "BaseBlock.h"
#include <vector>

// ”j•Ð
struct Debris 
{
    VECTOR pos;
    VECTOR velocity;
    float size;
    bool isAlive;
};

class BreakBlock : public BaseBlock
{
public:
    void Init(VECTOR startPos);
    void Update();
    void Draw();
    void OnHit(VECTOR playerPos);

private:
    std::vector<Debris> debrisList;
    static const float GRAVITY;
    static const float FRICTION;
};