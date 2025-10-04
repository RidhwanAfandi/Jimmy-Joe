/******************************************************************************/
/*!
\file		PauseMenu.h
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	2023-03-06
\brief		TBD

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#pragma once

extern bool paused;

//bool PauseLoad();
void InitPauseMenu();
void PauseMenuUpdate();
void DrawPauseMenu();
void PauseExit();