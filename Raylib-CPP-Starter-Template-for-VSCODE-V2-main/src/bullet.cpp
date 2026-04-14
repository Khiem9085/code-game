#include "bullet.h"
#include "raymath.h"

Bullet::Bullet(Vector2 pos, Vector2 dir, float spd) {
    position = pos;
    direction = dir;
    speed = spd;
    radius = 5.0f;
    color = YELLOW;
    active = true;
}

void Bullet::Update(const Vector2& playerPos) {
    position.x += direction.x * speed;
    position.y += direction.y * speed;

    // Nếu đạn bay ra khỏi màn hình thì tắt nó đi để đỡ tốn RAM
    if (position.x < 0 || position.x > 800 || position.y < 0 || position.y > 600) {
        active = false;
    }
}