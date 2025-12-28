#include "Projectile.hpp"
#include <cmath>

Vector2 projectilePos[MAX_PROJECTILES];
Vector2 projectileVel[MAX_PROJECTILES];
bool projectileActive[MAX_PROJECTILES];

const float gravity = 300.0f;

void InitProjectiles() {
    for (int i = 0; i < MAX_PROJECTILES; i++)
        projectileActive[i] = false;
}

void ShootProjectile(Vector2 origin, float angle, float power) {
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!projectileActive[i]) {
            projectileActive[i] = true;
            projectilePos[i] = origin;

            float rad = angle * DEG2RAD;
            projectileVel[i] = {
                cosf(rad) * power * 60,
                -sinf(rad) * power * 60
            };
            break;
        }
    }
}

void UpdateProjectiles() {
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!projectileActive[i]) continue;

        projectileVel[i].y += gravity * GetFrameTime();
        projectilePos[i].x += projectileVel[i].x * GetFrameTime();
        projectilePos[i].y += projectileVel[i].y * GetFrameTime();

        if (projectilePos[i].x > GetScreenWidth() ||
            projectilePos[i].y > GetScreenHeight()) {
            projectileActive[i] = false;
        }
    }
}

void DrawProjectiles() {
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (projectileActive[i])
            DrawCircleV(projectilePos[i], 6, BLACK);
    }
}