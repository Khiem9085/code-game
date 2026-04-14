#include <raylib.h>
#include <vector>
#include "player.h"
#include "enemy.h"
#include "bullet.h"
#include "experience.h"
#include "raymath.h"

int main() {
    InitWindow(800, 600, "PIXEL SURVIVOR - LEVEL UP MENU");
    SetTargetFPS(60);

    Player myPlayer;
    std::vector<Enemy> enemies;
    std::vector<Bullet> bullets;
    std::vector<Experience> xpGems;
    
    bool isLeveling = false; // Trạng thái dừng game để chọn nâng cấp

    enemies.push_back(Enemy({100, 100}, NORMAL));

    while (!WindowShouldClose()) {
        if (!isLeveling) {
            // --- LOGIC GAME CHẠY BÌNH THƯỜNG ---
            myPlayer.Update(myPlayer.position);
            for (auto& e : enemies) e.Update(myPlayer.position);

            // Tự động bắn
            if (myPlayer.attackTimer <= 0 && !enemies.empty()) {
                Vector2 dir = Vector2Normalize(Vector2Subtract(enemies[0].position, myPlayer.position));
                bullets.push_back(Bullet(myPlayer.position, dir, 10.0f));
                myPlayer.attackTimer = myPlayer.attackCooldown;
            }

            // Xử lý đạn trúng quái -> Rơi XP
            for (int b = 0; b < (int)bullets.size(); b++) {
                bullets[b].Update(myPlayer.position);
                for (int e = 0; e < (int)enemies.size(); e++) {
                    if (bullets[b].active && CheckCollisionCircles(bullets[b].position, 5, enemies[e].position, 15)) {
                        bullets[b].active = false;
                        enemies[e].hp -= myPlayer.damage;
                        if (enemies[e].hp <= 0) {
                            xpGems.push_back(Experience(enemies[e].position, 10)); // Rơi XP
                            enemies.erase(enemies.begin() + e);
                            enemies.push_back(Enemy({(float)GetRandomValue(0,800), (float)GetRandomValue(0,600)}, NORMAL));
                        }
                    }
                }
            }

            // Nhặt XP biến mất & Kiểm tra Level Up
            for (int i = 0; i < (int)xpGems.size(); i++) {
                if (xpGems[i].active && CheckCollisionCircles(myPlayer.position, 20, xpGems[i].position, 6)) {
                    xpGems[i].active = false;
                    myPlayer.currentXP += xpGems[i].value;
                    
                    // NẾU ĐỦ XP THÌ HIỆN MENU NÂNG CẤP
                    if (myPlayer.currentXP >= myPlayer.xpToNextLevel) {
                        isLeveling = true; 
                    }
                }
            }
            
            // Dọn rác XP
            for (auto it = xpGems.begin(); it != xpGems.end();) {
                if (!it->active) it = xpGems.erase(it); else ++it;
            }

        } else {
            // --- LOGIC KHI ĐANG HIỆN MENU NÂNG CẤP ---
            if (IsKeyPressed(KEY_ONE)) { myPlayer.speed += 1.0f; isLeveling = false; }
            if (IsKeyPressed(KEY_TWO)) { myPlayer.damage += 10; isLeveling = false; }
            if (IsKeyPressed(KEY_THREE)) { myPlayer.attackCooldown *= 0.7f; isLeveling = false; }

            if (!isLeveling) { // Sau khi chọn xong nâng cấp
                myPlayer.currentXP -= myPlayer.xpToNextLevel;
                myPlayer.level++;
                myPlayer.xpToNextLevel += 15; // Tăng yêu cầu XP cho level sau
            }
        }

        BeginDrawing();
            ClearBackground(BLACK);
            for (auto& gem : xpGems) gem.Draw();
            myPlayer.Draw();
            for (auto& e : enemies) { e.Draw(); e.DrawHP(); }
            for (auto& b : bullets) b.Draw();

            // UI THANH MÁU & XP
            DrawRectangle(20, 20, (float)myPlayer.hp/myPlayer.maxHp * 200, 20, RED);
            DrawRectangle(20, 45, (float)myPlayer.currentXP/myPlayer.xpToNextLevel * 200, 10, SKYBLUE);
            DrawText(TextFormat("Level: %i", myPlayer.level), 20, 60, 20, WHITE);

            // HIỆN BẢNG CHỌN NẾU ĐANG LEVEL UP
            if (isLeveling) {
                DrawRectangle(0, 0, 800, 600, Fade(BLACK, 0.7f));
                DrawText("LEVEL UP! CHOOSE AN UPGRADE:", 180, 200, 25, YELLOW);
                DrawText("Press 1: +Movement Speed", 220, 260, 20, WHITE);
                DrawText("Press 2: +Bullet Damage", 220, 300, 20, WHITE);
                DrawText("Press 3: +Attack Speed", 220, 340, 20, WHITE);
            }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}