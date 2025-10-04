/******************************************************************************/
/*!
\file		GameState_DevTools.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	2024-03-09
\brief		Dev Tool Scene that contains a few helpful developer tools.

			DevTool - Change GameState. Change to a specified GameState between 1-7 by
			pressing the corresponding number key.

			Currennt key mapping:
			{AEVK_1, GS_MAINMENU},
			{AEVK_2, GS_GAME},
			{AEVK_3, GS_CREDITS},
			{AEVK_4, GS_LOGO},
			{AEVK_5, GS_LEADERBOARD},
			{AEVK_6, GS_RESTART},
			{AEVK_7, GS_QUIT}

			DevTool - UI. Allows for easier creation of UI by letting user create
			boxes with textures and moving them around to check the positon and scale
			of the UI they need to place.

			-----------------------------------------------------------------
			CONTROLS FOR BOXES:
			X - Spawns in a box

			C - Cycle the current selected box
			V - Cycle the textures

			Arrow Keys - Move current box position

			Q + Minus - Decrease current box X scale
			Q + Equal - Increase current box X scale

			W + Minus - Decrease current box Y scale
			W + Equal - Increase current box Y scale

			B - Destroy current box
			-----------------------------------------------------------------
			CONTROLS FOR TEXTS:

			G - Spawns in a TEST text

			LSHIFT + Arrow Keys - Move current text position

			T - Cycle the current selected text

			LSHIFT + Minus = Decrease text scale
			LSHIFT + Equal = Increase text scale

			-----------------------------------------------------------------
			FINE TUNE SETTINGS:

			U - Decrease scale step (how much the box/text scales by 1 button press)
			I - Increase scale step (how much the box/text scales by 1 button press)

			J - Decrease move step (how far the box/text moves by 1 button press)
			K - Increase move step (how far the box/text moves by 1 button press)

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/


#include <AEEngine.h>
#include "DevTool_UI.h"
#include "DevTool_ChangeScene.h"

bool DevToolsLoad() {
	return true;
}

void DevToolsStart() {
	InitAssets();
}

void DevToolsUpdate() {
	DevToolsUIUpdate();

	CheckSceneChange();
}

void DevToolsDraw() {
	DrawBoxes();

	DrawTexts();
}

void DevToolsExit() {
	FreeAssets();
}