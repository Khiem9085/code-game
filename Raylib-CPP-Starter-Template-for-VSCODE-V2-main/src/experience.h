#pragma once
#include "entity.h"

class Experience : public Entity {
public:
    int value;
    bool active;

    Experience(Vector2 pos, int val) {
        position = pos;
        value = val;
        radius = 5.0f;
        color = SKYBLUE; // Màu xanh đặc trưng cho XP
        active = true;
    }

    void Update(const Vector2& playerPos) override {
        // XP gem không di chuyển, chỉ chờ player nhặt
    }
};