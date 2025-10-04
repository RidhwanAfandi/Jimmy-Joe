/******************************************************************************/
/*!
\file		GameStateManager.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	February 20, 2024
\brief		GameStateManager script that manages the game state of the game.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
/******************************************************************************/

#include "GameStateManager.h"

// HEADER FILES FOR SCENES TO INCLUDE
#include "Game.h"
#include "Game2.h"
#include "GameState_MainMenu.h"
#include "gamestate_Credits.h"
#include "GameState_Logo.h"
#include "GameState_Leaderboard.h"
#include "GameState_ModeSelect.h"

#ifdef _DEBUG
#include "GameState_DevTools.h"
#endif

// variables to keep track the current, previous and next game state
unsigned int gGameStateInit;
unsigned int gGameStateCurr;
unsigned int gGameStatePrev;
unsigned int gGameStateNext;

// pointer to functions for game state life cycles functions
bool (*GameStateLoad)() = 0;
void (*GameStateStart)() = 0;
void (*GameStateUpdate)() = 0;
void (*GameStateDraw)()	= 0;
void (*GameStateExit)() = 0;

// Function to change game state
void SetGameState(bool (*load)(), void (*start)(), void (*update)(), void (*draw)(), void (*exit)()) {
	GameStateLoad = load;
	GameStateStart = start;
	GameStateUpdate = update;
	GameStateDraw = draw;
	GameStateExit = exit;
}


/// <summary>
/// Start the game by initing GSM variables.
/// </summary>
/// <param name="gameStateInit"> Default starting game state. </param>
void GameStateManagerStart(unsigned int gameStateInit)
{
	// set the initial game state
	gGameStateInit = gameStateInit;

	// reset the current, previous and next game
	gGameStateCurr = gGameStatePrev = gGameStateNext = gGameStateInit;

	// call the update to set the function pointers
	GameStateManagerUpdate();
}

/// <summary>
/// Update GSM accordingly.
/// </summary>
void GameStateManagerUpdate()
{
	if ((gGameStateCurr == GS_RESTART) || (gGameStateCurr == GS_QUIT))
		return;

	switch (gGameStateCurr)
	{
		// SET YOUR GAME STATES HERE.
	case GS_LEADERBOARD:
		SetGameState(LeaderboardLoad, LeaderboardStart, LeaderboardUpdate, LeaderboardDraw, LeaderboardExit);
		break;
	case GS_LOGO:
		SetGameState(LogoLoad, LogoStart, LogoUpdate, LogoDraw, LogoExit);
		break;
	case GS_MAINMENU:
		SetGameState(MainMenuLoad, MainMenuStart, MainMenuUpdate, MainMenuDraw, MainMenuExit);
		break;
	case GS_CREDITS:
		SetGameState(CreditsLoad, CreditsStart, CreditsUpdate, CreditsDraw, CreditsExit);
		break;
	case GS_GAME:
		SetGameState(Game_Load, Game_Start, Game_Update, Game_Draw, Game_Exit);
		break;
	case GS_GAME2:
		SetGameState(Game2_Load, Game2_Start, Game2_Update, Game2_Draw, Game2_Exit);
		break;
	case GS_MODESELECT:
		SetGameState(ModeSelectLoad, ModeSelectStart, ModeSelectUpdate, ModeSelectDraw, ModeSelectExit);
		break;
		// Only enabled if in debug mode
#ifdef _DEBUG
	case GS_DEVTOOLS:
		SetGameState(DevToolsLoad, DevToolsStart, DevToolsUpdate, DevToolsDraw, DevToolsExit);
		break;
#endif
	default:
		AE_FATAL_ERROR("invalid state!");
	}
}