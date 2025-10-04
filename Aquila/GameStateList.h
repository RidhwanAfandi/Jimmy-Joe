/******************************************************************************/
/*!
\file		GameStateList.h
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	2024-02-20
\brief		Game state lish header that contains all the possible game states.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
/******************************************************************************/

#pragma once

// Enum to represent all possible game states.
enum
{
	// list of all game states 
	GS_MAINMENU = 0,
	GS_GAME,
	GS_GAME2,
	GS_CREDITS,
	GS_LOGO,
	GS_LEADERBOARD,
	GS_MODESELECT,

	// Only enabled if in debug mode
#ifdef _DEBUG
	GS_DEVTOOLS,
#endif
	
	// special game state. DO NOT CHANGE!!!
	GS_RESTART,
	GS_QUIT, 
	GS_NONE
};