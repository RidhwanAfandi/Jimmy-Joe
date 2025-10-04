/******************************************************************************/
/*!
\file		UIConfirmPrompt.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	2023-03-06
\brief		TBD

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#include <vector>

#include "UIConfirmPrompt.h"
#include "Main.h"

namespace {
	std::vector<AEGfxTexture*> textures;
}

ConfirmPrompt InitConfirmPrompt() {
	ConfirmPrompt localConfirmPrompt;

	localConfirmPrompt.textFont = AEGfxCreateFont("Assets/liberation-mono.ttf", 30);

	AEGfxTexture* confirmPromptTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/panel_beigeLight.png");
	AEGfxTexture* buttonTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_brown.png");
	AEGfxTexture* buttonClickedTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_brown_pressed.png");

	textures.push_back(confirmPromptTexture);
	textures.push_back(buttonTexture);
	textures.push_back(buttonClickedTexture);

	OnButtonClick yesButtonOnClick, noButtonOnClick;

	Button yesButton = InitButton(-120.f, -80.f, 160.f, 70.f, buttonTexture, yesButtonOnClick, RECTANGLE, buttonClickedTexture, "YES", 1.2f, -0.19f, -0.193f, { 0.0f, 0.0f, 0.0f, 1.f });
	Button noButton = InitButton(120.f, -80.f, 160.f, 70.f, buttonTexture, noButtonOnClick, RECTANGLE, buttonClickedTexture, "NO", 1.16f, 0.13f, -0.193f, { 0.0f, 0.0f, 0.0f, 1.f });

	localConfirmPrompt.yesButton = yesButton;
	localConfirmPrompt.noButton = noButton;

	localConfirmPrompt.background = InitBox(0, 0, 500, 300, confirmPromptTexture);

	localConfirmPrompt.showPrompt = false;
	localConfirmPrompt.textPrompt = "ARE YOU SURE?";

	localConfirmPrompt.fadeBox = InitBox(0, 0, 1600, 900);

	return localConfirmPrompt;
}

void PromptUpdate(ConfirmPrompt* localConfirmPrompt) {
	if (localConfirmPrompt->showPrompt) {
		UpdateButton(&localConfirmPrompt->yesButton);
		UpdateButton(&localConfirmPrompt->noButton);
	}
}

void ShowPrompt() {
	confirmPrompt.showPrompt = true;
	//confirmPrompt->textPrompt = text;
}

void HidePrompt() {
	confirmPrompt.showPrompt = false;
	//confirmPrompt->textPrompt = text;
}

void DrawPrompt(ConfirmPrompt* localConfirmPrompt) {
	if (localConfirmPrompt->showPrompt) {
		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		AEGfxSetColorToMultiply(0.0f, 0.0f, 0.0f, 0.8f);
		AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
		AEGfxSetBlendMode(AE_GFX_BM_BLEND);

		AEGfxSetTransform(localConfirmPrompt->fadeBox.transform.m);
		AEGfxMeshDraw(localConfirmPrompt->fadeBox.boxMesh, AE_GFX_MDM_TRIANGLES);

		DrawBox(&localConfirmPrompt->background);

		DrawButton(&localConfirmPrompt->yesButton, localConfirmPrompt->textFont);
		DrawButton(&localConfirmPrompt->noButton, localConfirmPrompt->textFont);

		AEGfxPrint(localConfirmPrompt->textFont, localConfirmPrompt->textPrompt.c_str(), -0.21f, 0.18f, 1.5f, 0.f, 0.f, 0.f, 1.f);
	}
	else {
		// Cant fix a bug with using vectors to manage buttons so this will have to do
		if (localConfirmPrompt->yesButton.isClicked) {
			localConfirmPrompt->yesButton.clickTime += (float)AEFrameRateControllerGetFrameTime();
			if (localConfirmPrompt->yesButton.clickTime >= 0.1f) {
				localConfirmPrompt->yesButton.buttonCurrentTexture = localConfirmPrompt->yesButton.buttonDefaultTexture;
				localConfirmPrompt->yesButton.isClicked = false;
			}
		}

		if (localConfirmPrompt->noButton.isClicked) {
			localConfirmPrompt->noButton.clickTime += (float)AEFrameRateControllerGetFrameTime();
			if (localConfirmPrompt->noButton.clickTime >= 0.1f) {
				localConfirmPrompt->noButton.buttonCurrentTexture = localConfirmPrompt->noButton.buttonDefaultTexture;
				localConfirmPrompt->noButton.isClicked = false;
			}
		}
	}
}

void FreePrompt(ConfirmPrompt* localConfirmPrompt) {
	FreeBox(&localConfirmPrompt->background);
	FreeBox(&localConfirmPrompt->fadeBox);
	FreeButton(&localConfirmPrompt->yesButton);
	FreeButton(&localConfirmPrompt->noButton);

	for (AEGfxTexture*& texture : textures) {
		AEGfxTextureUnload(texture);
		texture = nullptr;
	}

	textures.clear();

	AEGfxDestroyFont(localConfirmPrompt->textFont);
}