/******************************************************************************/
/*!
\file		UIConfirmPrompt.h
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

#include <AEEngine.h>
#include "string"

#include "UIBox.h"
#include "UIButton.h"

struct ConfirmPrompt {

	// Translucent blade fade effect
	Box fadeBox{};

	Box background{};

	Button yesButton{};
	Button noButton{};

	std::string textPrompt{};

	s8 textFont{};

	bool showPrompt{};
};

void ShowPrompt();
void HidePrompt();

ConfirmPrompt InitConfirmPrompt();
void PromptUpdate(ConfirmPrompt* confirmPrompt);
void DrawPrompt(ConfirmPrompt* confirmPrompt);
void FreePrompt(ConfirmPrompt* confirmPrompt);