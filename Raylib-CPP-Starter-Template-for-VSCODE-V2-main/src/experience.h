#pragma once
#include "entity.h"

class Experience : public Entity {
public:
    int value;
    bool active; // Thêm biến này để quản lý việc biến mất

    Experience(Vector2 pos, int val) {
        position = pos;
        value = val;
        radius = 6.0f;
        color = SKYBLUE;
        active = true; // Lúc mới rơi ra luôn là true
    }

    void Update(const Vector2& playerPos) override {
        // Experience items are static and do not need per-frame updates.
    }
};