#include "Player.hpp"
#include "Projectile.hpp"

Vector2 playerPos;
int playerHP;
float angle;
float power;

Texture2D playerTex;
Texture2D backgroundTex;

Sound shootSound;
Sound damageSound;

void InitPlayer() {
    playerTex = LoadTexture("assets/shotgun.png");
    backgroundTex = LoadTexture("assets/background.png");

    shootSound = LoadSound("assets/shoot.wav");
    damageSound = LoadSound("assets/damage.wav");

    ResetPlayer();
}

void ResetPlayer() {
    playerPos = { 80, (float)GetScreenHeight() - 80 };
    playerHP = 100;
    angle = 45.0f;
    power = 10.0f;
}

void UpdatePlayer() {
    if (IsKeyDown(KEY_UP)) angle += 60 * GetFrameTime();
    if (IsKeyDown(KEY_DOWN)) angle -= 60 * GetFrameTime();
    if (IsKeyDown(KEY_RIGHT)) power += 10 * GetFrameTime();
    if (IsKeyDown(KEY_LEFT)) power -= 10 * GetFrameTime();

    if (IsKeyPressed(KEY_SPACE)) {
        ShootProjectile(playerPos, angle, power);
        PlaySound(shootSound);
    }
}

void DrawPlayer() {
    Rectangle src = { 0, 0, (float)playerTex.width, (float)playerTex.height };
    Rectangle dst = { playerPos.x, playerPos.y, 64, 32 };
    DrawTexturePro(playerTex, src, dst, { 0,0 }, 0.0f, WHITE);
}

void DrawHUD() {
    DrawText(TextFormat("HP: %d", playerHP), 20, 20, 20, RED);
    DrawText(TextFormat("Angulo: %.1f", angle), 20, 45, 20, BLACK);
    DrawText(TextFormat("Potencia: %.1f", power), 20, 70, 20, BLACK);
}

void DamagePlayer(int dmg) {
    playerHP -= dmg;
    PlaySound(damageSound);
    if (playerHP < 0) playerHP = 0;
}

int GetPlayerHP() {
    return playerHP;
}

void DrawBackground() {
    DrawTexture(backgroundTex, 0, 0, WHITE);
}

void UnloadAssets() {
    UnloadTexture(playerTex);
    UnloadTexture(backgroundTex);
    UnloadSound(shootSound);
    UnloadSound(damageSound);
}