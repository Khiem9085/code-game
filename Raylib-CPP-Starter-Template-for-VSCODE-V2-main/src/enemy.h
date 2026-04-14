#pragma once
#include "entity.h"

enum EnemyType { NORMAL, FAST, TANK };

class Enemy : public Entity {
public:
    int hp;
    int maxHp;
    int damage;
    float speed;
    float shootTimer = 0.0f;
    float shootCooldown = 0.0f;
    EnemyType type;

    Enemy(Vector2 pos, EnemyType t) {
        position = pos;
        type = t;
        radius = 15.0f;
        
        if (type == NORMAL) {
            speed = 1.8f;
            hp = maxHp = 30;
            damage = 5;
            color = RED;
        } 
        else if (type == FAST) {
            speed = 2.6f;
            hp = maxHp = 20;
            damage = 5;
            color = ORANGE;
        } 
        else if (type == TANK) {
            speed = 1.2f;
            hp = maxHp = 70;
            damage = 10;
            color = MAROON;
            shootCooldown = 2.0f;
        }
    }

    void Update(const Vector2& playerPos) override;
    
    void DrawHP() {
        float width = 30;
        DrawRectangle(position.x - width/2, position.y - 25, width, 4, DARKGRAY);
        float healthWidth = (float)hp / maxHp * width;
        if (healthWidth > 0) DrawRectangle(position.x - width/2, position.y - 25, healthWidth, 4, RED);
    }
};