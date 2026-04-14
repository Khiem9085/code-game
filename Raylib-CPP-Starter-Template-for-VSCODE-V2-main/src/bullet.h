#pragma once
#include <raylib.h>
#include "entity.h"

class Bullet : public Entity {
public:
    Vector2 direction;
    float speed;
    bool active;

    Bullet(Vector2 pos, Vector2 dir, float spd);
    void Update(const Vector2& playerPos) override;
};