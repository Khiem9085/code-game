#include "enemy.h"
#include <raymath.h> // Thư viện này để tính toán Vector cho nhanh

void Enemy::Update(const Vector2& playerPos) {
    // Tính hướng từ Quái đến Player
    Vector2 direction = Vector2Subtract(playerPos, position);
    
    // Chuẩn hóa hướng (để quái không bay quá nhanh khi ở xa)
    direction = Vector2Normalize(direction);
    
    // Di chuyển về phía Player
    position.x += direction.x * speed;
    position.y += direction.y * speed;

    if (shootTimer > 0) {
        shootTimer -= GetFrameTime();
    }
}