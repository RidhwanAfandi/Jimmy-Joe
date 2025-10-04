/******************************************************************************/
/*!
\file		GameState_Leaderboard.h
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	TBD
\brief		TBD

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/


#pragma once

extern int currentScore;
extern bool submitScore;

bool LeaderboardLoad();
void LeaderboardStart();
void LeaderboardUpdate();
void LeaderboardDraw();
void LeaderboardExit();
