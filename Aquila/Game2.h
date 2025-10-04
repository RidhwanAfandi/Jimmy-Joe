#pragma once

#include <AEEngine.h>
#include <vector>

bool Game2_Load();
void Game2_Start();
void Game2_Update();
void Game2_Draw();
void Game2_Exit();
// In Game.h
extern float distancePlayers(AEVec2 pos1, AEVec2 pos2);
