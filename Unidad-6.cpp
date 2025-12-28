#include "raylib.h"
#include "GameState.hpp"
#include "Player.hpp"
#include "Enemy.hpp"
#include "Projectile.hpp"

GameState currentState = MENU;

int main() {
    InitWindow(1000, 700, "Operacion: Furia Cinetica");
    SetTargetFPS(60);

    InitAudioDevice();

    InitPlayer();
    InitEnemies();
    InitProjectiles();

    while (!WindowShouldClose()) {

        if (currentState == MENU) {
            if (IsKeyPressed(KEY_ENTER)) {
                ResetPlayer();
                ResetEnemies();
                currentState = PLAYING;
            }
            if (IsKeyPressed(KEY_ESCAPE)) break;
        }
        else if (currentState == PLAYING) {
            UpdatePlayer();
            UpdateProjectiles();
            UpdateEnemies();
            CheckProjectileEnemyCollision();

            if (GetPlayerHP() <= 0)
                currentState = GAME_OVER;
        }
        else if (currentState == GAME_OVER) {
            if (IsKeyPressed(KEY_ENTER)) {
                ResetPlayer();
                ResetEnemies();
                currentState = PLAYING;
            }
            if (IsKeyPressed(KEY_ESCAPE)) break;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawBackground();

        if (currentState == MENU) {
            DrawText("OPERACION: FURIA CINETICA", 220, 200, 40, BLACK);
            DrawText("ENTER - Comenzar", 400, 300, 25, DARKGREEN);
            DrawText("ESC - Salir", 430, 340, 25, RED);
        }
        else if (currentState == PLAYING) {
            DrawEnemies();
            DrawProjectiles();
            DrawPlayer();
            DrawHUD();
        }
        else if (currentState == GAME_OVER) {
            DrawText("GAME OVER", 380, 260, 50, RED);
            DrawText("ENTER - Reintentar", 360, 330, 25, BLACK);
            DrawText("ESC - Salir", 400, 370, 25, BLACK);
        }

        EndDrawing();
    }

    UnloadEnemyAssets();
    UnloadAssets();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}