#pragma once
#include "raylib.h"

void InitPlayer();
void UpdatePlayer();
void DrawPlayer();
void DrawHUD();
void DamagePlayer(int dmg);
void ResetPlayer();
int GetPlayerHP();
void DrawBackground();
void UnloadAssets();