#include "Game.hpp"
#include "raylib.h"
#include "Player.hpp"
#include "Enemy.hpp"
#include "Projectile.hpp"

void InitGame() {
    InitPlayer();
    InitEnemies();
}

void UpdateGame() {
    UpdatePlayer();
    UpdateProjectiles();
    UpdateEnemies();

    CheckProjectileEnemyCollision();
    
}

void DrawGame() {
    BeginDrawing();
    ClearBackground(BLACK);

    DrawPlayer();
    DrawProjectiles();
    DrawEnemies();
    DrawHUD();

    EndDrawing();
}