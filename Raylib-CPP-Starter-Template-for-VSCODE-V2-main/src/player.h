#pragma once
#include "entity.h"

class Player : public Entity {
public:
    int hp = 100;
    int maxHp = 100;
    int damage = 10;
    float attackCooldown = 0.8f;
    float attackTimer = 0.0f;
    float speed;
    
    int level = 1;
    int currentXP = 0;
    int xpToNextLevel = 20;

    Player() {
        position = { 400, 300 };
        speed = 3.5f;
        radius = 20.0f;
        color = BLUE;
    }

    void Update(const Vector2& playerPos) override {
        if (IsKeyDown(KEY_W)) position.y -= speed;
        if (IsKeyDown(KEY_S)) position.y += speed;
        if (IsKeyDown(KEY_A)) position.x -= speed;
        if (IsKeyDown(KEY_D)) position.x += speed;

        if (position.x < radius) position.x = radius;
        if (position.x > 800 - radius) position.x = 800 - radius;
        if (position.y < radius) position.y = radius;
        if (position.y > 600 - radius) position.y = 600 - radius;

        if (attackTimer > 0) attackTimer -= GetFrameTime();
    }
};