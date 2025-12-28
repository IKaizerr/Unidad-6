#include "Enemy.hpp"
#include "Projectile.hpp"
#include "Player.hpp"

Rectangle enemyRect[MAX_ENEMIES];
Vector2 enemyVel[MAX_ENEMIES];
Texture2D enemyTex;
Sound spawnSound;

void InitEnemies() {
    enemyTex = LoadTexture("assets/goose.png");
    spawnSound = LoadSound("assets/spawn.wav");
    ResetEnemies();
}

void ResetEnemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemyRect[i] = {
            (float)GetRandomValue(200, GetScreenWidth() - 60),
            -(float)GetRandomValue(50, 300),
            48, 48
        };
        enemyVel[i] = { 0.0f, 1.5f };
    }
}

void UpdateEnemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemyRect[i].y += enemyVel[i].y;

        if (enemyRect[i].y > GetScreenHeight()) {
            DamagePlayer(5);
            PlaySound(spawnSound);

            enemyRect[i].y = -(float)GetRandomValue(50, 300);
            enemyRect[i].x = (float)GetRandomValue(200, GetScreenWidth() - 60);
        }
    }
}

void DrawEnemies() {
    Rectangle src = { 0, 0, (float)enemyTex.width, (float)enemyTex.height };

    for (int i = 0; i < MAX_ENEMIES; i++) {
        Rectangle dst = { enemyRect[i].x, enemyRect[i].y, 48, 48 };
        DrawTexturePro(enemyTex, src, dst, { 0,0 }, 0.0f, WHITE);
    }
}

void CheckProjectileEnemyCollision() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        for (int j = 0; j < MAX_PROJECTILES; j++) {
            if (projectileActive[j] &&
                CheckCollisionCircleRec(projectilePos[j], 6, enemyRect[i])) {

                projectileActive[j] = false;
                enemyRect[i].y = -(float)GetRandomValue(50, 300);
                enemyRect[i].x = (float)GetRandomValue(200, GetScreenWidth() - 60);
            }
        }
    }
}

void UnloadEnemyAssets() {
    UnloadTexture(enemyTex);
    UnloadSound(spawnSound);
}