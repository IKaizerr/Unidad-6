#pragma once
#include "raylib.h"

#define MAX_PROJECTILES 20

extern Vector2 projectilePos[MAX_PROJECTILES];
extern Vector2 projectileVel[MAX_PROJECTILES];
extern bool projectileActive[MAX_PROJECTILES];

void InitProjectiles();
void ShootProjectile(Vector2 origin, float angle, float power);
void UpdateProjectiles();
void DrawProjectiles();