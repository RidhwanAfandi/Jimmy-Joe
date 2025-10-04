/******************************************************************************/
/*!
\file		GameStateManager.h
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	February 20, 2024
\brief		GameStateManager header that manages the game state of the game, defines a few variables to use.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
/******************************************************************************/

#pragma once

#include "GameStateList.h"

extern unsigned int gGameStateStart;
extern unsigned int gGameStateCurr;
extern unsigned int gGameStatePrev;
extern unsigned int gGameStateNext;

extern bool (*GameStateLoad)();
extern void (*GameStateStart)();
extern void (*GameStateUpdate)();
extern void (*GameStateDraw)();
extern void (*GameStateExit)();

// To be called in main script to start the game
void GameStateManagerStart(unsigned int gameStateStart);

// update is used to set the function pointers
void GameStateManagerUpdate();
