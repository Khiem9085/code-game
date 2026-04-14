#pragma once
#include <raylib.h>

class Entity {
public:
    Vector2 position; // Tọa độ x, y
    float radius;     // Kích thước (vì ta dùng hình tròn làm pixel)
    Color color;      // Màu sắc

    // Hàm ảo: 'virtual' nghĩa là lớp cha chỉ đặt tên, lớp con sẽ tự viết nội dung
    virtual void Update(const Vector2& playerPos) = 0; 
    
    // Hàm vẽ chung cho tất cả
    void Draw() const {
        DrawCircleV(position, radius, color);
    }
};