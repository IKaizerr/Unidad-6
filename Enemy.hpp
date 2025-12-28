#pragma once
#include "raylib.h"

#define MAX_ENEMIES 6

void InitEnemies();
void UpdateEnemies();
void DrawEnemies();
void CheckProjectileEnemyCollision();
void ResetEnemies();
void UnloadEnemyAssets();