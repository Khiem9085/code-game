#include <raylib.h>
#include <vector>
#include "player.h"
#include "enemy.h"
#include "bullet.h"
#include "experience.h"
#include "raymath.h"

int main() {
    InitWindow(800, 600, "PIXEL SURVIVOR - FULL GAME");
    SetTargetFPS(60);

    Player myPlayer;
    std::vector<Enemy> enemies;
    std::vector<Bullet> bullets;
    std::vector<Experience> xpGems;
    
    bool isLeveling = false;
    bool gameOver = false;
    float damageCooldown = 0.0f;

    // Khởi tạo quái ban đầu
    for(int i=0; i<5; i++) enemies.push_back(Enemy({(float)GetRandomValue(0,800), (float)GetRandomValue(0,600)}, NORMAL));

    while (!WindowShouldClose()) {
        if (!gameOver && !isLeveling) {
            myPlayer.Update(myPlayer.position);
            if (damageCooldown > 0) damageCooldown -= GetFrameTime();

            // 1. TỰ ĐỘNG BẮN (AUTO ATTACK) [cite: 17, 187]
            if (myPlayer.attackTimer <= 0 && !enemies.empty()) {
                Vector2 dir = Vector2Normalize(Vector2Subtract(enemies[0].position, myPlayer.position));
                bullets.push_back(Bullet(myPlayer.position, dir, 10.0f));
                myPlayer.attackTimer = myPlayer.attackCooldown;
            }

            // 2. CẬP NHẬT QUÁI & VA CHẠM PLAYER [cite: 29, 89]
            for (int i = 0; i < (int)enemies.size(); i++) {
                enemies[i].Update(myPlayer.position);
                if (CheckCollisionCircles(myPlayer.position, myPlayer.radius, enemies[i].position, enemies[i].radius)) {
                    if (damageCooldown <= 0) {
                        myPlayer.hp -= enemies[i].damage;
                        damageCooldown = 0.5f;
                    }
                }
            }

            // 3. VA CHẠM ĐẠN & QUÁI (RƠI XP) [cite: 90, 91]
            for (int b = 0; b < (int)bullets.size(); b++) {
                bullets[b].Update(myPlayer.position);
                for (int e = 0; e < (int)enemies.size(); e++) {
                    if (bullets[b].active && CheckCollisionCircles(bullets[b].position, 5, enemies[e].position, 15)) {
                        bullets[b].active = false;
                        enemies[e].hp -= myPlayer.damage;
                        if (enemies[e].hp <= 0) {
                            int xpVal = (enemies[e].type == TANK) ? 10 : (enemies[e].type == FAST ? 7 : 5);
                            xpGems.push_back(Experience(enemies[e].position, xpVal));
                            enemies.erase(enemies.begin() + e);
                            enemies.push_back(Enemy({(float)GetRandomValue(0,800), (float)GetRandomValue(0,600)}, (EnemyType)GetRandomValue(0,2)));
                        }
                    }
                }
            }

            // 4. NHẶT XP & LEVEL UP [cite: 51, 53]
            for (int i = 0; i < (int)xpGems.size(); i++) {
                if (xpGems[i].active && CheckCollisionCircles(myPlayer.position, 20, xpGems[i].position, 5)) {
                    xpGems[i].active = false;
                    myPlayer.currentXP += xpGems[i].value;
                    if (myPlayer.currentXP >= myPlayer.xpToNextLevel) isLeveling = true;
                }
            }
            
            if (myPlayer.hp <= 0) gameOver = true;

        } else if (isLeveling) {
            // MENU NÂNG CẤP [cite: 57, 62]
            if (IsKeyPressed(KEY_ONE)) { myPlayer.speed += 0.5f; isLeveling = false; }
            if (IsKeyPressed(KEY_TWO)) { myPlayer.damage += 5; isLeveling = false; }
            if (IsKeyPressed(KEY_THREE)) { myPlayer.attackCooldown *= 0.8f; isLeveling = false; }
            
            if (!isLeveling) { // Reset XP sau khi chọn
                myPlayer.currentXP -= myPlayer.xpToNextLevel;
                myPlayer.level++;
                myPlayer.xpToNextLevel += 15;
            }
        }

        BeginDrawing();
            ClearBackground(BLACK);
            for (auto& gem : xpGems) gem.Draw();
            myPlayer.Draw();
            for (auto& e : enemies) { e.Draw(); e.DrawHP(); }
            for (auto& b : bullets) b.Draw();

            // UI: HP & XP Ở GÓC TRÁI [cite: 154]
            DrawRectangle(20, 20, 200, 20, DARKGRAY);
            DrawRectangle(20, 20, (float)myPlayer.hp/myPlayer.maxHp * 200, 20, RED);
            DrawRectangle(20, 45, 200, 10, DARKBLUE);
            DrawRectangle(20, 45, (float)myPlayer.currentXP/myPlayer.xpToNextLevel * 200, 10, SKYBLUE);
            DrawText(TextFormat("Level: %i", myPlayer.level), 20, 60, 20, WHITE);

            if (isLeveling) {
                DrawRectangle(0, 0, 800, 600, Fade(BLACK, 0.5f));
                DrawText("LEVEL UP! 1: Speed, 2: Damage, 3: Fire Rate", 150, 300, 20, YELLOW);
            }
            if (gameOver) DrawText("GAME OVER! Press R to Restart", 250, 300, 20, RED);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}