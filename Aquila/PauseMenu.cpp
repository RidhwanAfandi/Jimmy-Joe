/******************************************************************************/
/*!
\file		PauseMenu.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	2023-03-06
\brief		TBD

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/


#include <AEEngine.h>
#include <vector>
#include <functional>

#include "UIButton.h"
#include "UIBox.h"
#include "UIConfirmPrompt.h"
#include "GameStateManager.h"
#include "UISliderHandler.h"
#include "TutorialPopup.h"

#include "Main.h"

bool paused;

// REPLACE WITH REAL VOLUME
float musicValue = 30.f;
float sfxValue = 30.f;

namespace {
	std::vector<Button> buttons;
	std::vector<Box> boxes;

	Box fadeBox;

	s8 textFont;

	std::vector<AEGfxTexture*> textures;

	Slider musicSlider;
	Slider sfxSlider;

	void RestartGameOnClick() {
		ShowPrompt();

		confirmPrompt.yesButton.onButtonClick = []() {
			gGameStateNext = GS_RESTART;
			};

		confirmPrompt.noButton.onButtonClick = []() {
			HidePrompt();
			};
	}

	void MainMenuOnClick() {
		ShowPrompt();

		confirmPrompt.yesButton.onButtonClick = []() {
			gGameStateNext = GS_MAINMENU;
			};

		confirmPrompt.noButton.onButtonClick = []() {
			HidePrompt();
			};
	}

	void QuitGameOnClick() {
		ShowPrompt();

		confirmPrompt.yesButton.onButtonClick = []() {
			gGameStateNext = GS_QUIT;
			};

		confirmPrompt.noButton.onButtonClick = []() {
			HidePrompt();
			};
	}

	void CloseOnClick() {
		paused = false;
	}

	void CloseTutorialOnClick() {
		for (Button& button : buttons) {
			button.active = true;
		}

		showTutorial = false;
	}

	void TutorialOnClick() {
		showTutorial = true;

		for (Button& button : buttons) {
			button.active = false;
		}

		OnButtonClick closeOnClick = []() {
			for (Button& button : buttons) {
				button.active = true;
			}

			showTutorial = false;

			};

		ChangeCloseButtonOnClick(CloseTutorialOnClick);
	}
}

void InitPauseMenu() {
	paused = false;

	textFont = AEGfxCreateFont("Assets/liberation-mono.ttf", 30);

	AEGfxTexture* buttonTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_grey.png");
	AEGfxTexture* buttonClickedTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_grey_pressed.png");
	AEGfxTexture* buttonRoundTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonRound_grey.png");
	AEGfxTexture* barTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/barBack_horizontalMid.png");
	AEGfxTexture* handleTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonRound_grey.png");
	AEGfxTexture* boxTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/panelInset_blue.png");

	textures.push_back(buttonTexture);
	textures.push_back(buttonClickedTexture);
	textures.push_back(buttonRoundTexture);
	textures.push_back(boxTexture);
	textures.push_back(barTexture);
	textures.push_back(handleTexture);

	Button restartButton = InitButton(-300.f, -150.f, 240.f, 100.f, buttonTexture, RestartGameOnClick, RECTANGLE, buttonClickedTexture, "RESTART GAME", 1.f, -0.51f, -0.35f, {0.0f, 0.0f, 0.0f, 1.f});
	Button mainMenuButton = InitButton(300.f, -150.f, 240.f, 100.f, buttonTexture, MainMenuOnClick, RECTANGLE, buttonClickedTexture, "EXIT TO MAIN MENU", 0.7f, 0.242f, -0.34f, { 0.0f, 0.0f, 0.0f, 1.f});
	Button quitGameButton = InitButton(0.f, -300.f, 240.f, 100.f, buttonTexture, QuitGameOnClick, RECTANGLE, buttonClickedTexture, "QUIT GAME", 1.2f, -0.12f, -0.68f, { 0.0f, 0.0f, 0.0f, 1.f });
	Button closeButton = InitButton(460.f, 280.f, 220.f, 100.f, buttonTexture, CloseOnClick, RECTANGLE, buttonClickedTexture, "RESUME GAME", 1.0f, 0.451f, 0.61f, {0.0f, 0.0f, 0.0f, 1.f});
	Button tutorialButton = InitButton(-460.f, 280.f, 220.f, 100.f, buttonTexture, TutorialOnClick, RECTANGLE, buttonClickedTexture, "HOW TO PLAY", 1.0f, -0.698f, 0.61f, { 0.0f, 0.0f, 0.0f, 1.f });


	buttons.push_back(restartButton);
	buttons.push_back(mainMenuButton);
	buttons.push_back(closeButton);
	buttons.push_back(quitGameButton);
	buttons.push_back(tutorialButton);

	Box pauseBackground = InitBox(0, 0, 1300, 800, boxTexture);
	boxes.push_back(pauseBackground);

	fadeBox = InitBox(0, 0, 1600, 900);

	musicSlider = InitSlider(-270.f, 50.f, 350.f, 35.f, 0.f, 100.f, musicValue, barTexture, handleTexture, 60.f);
	sfxSlider = InitSlider(270.f, 50.f, 350.f, 35.f, 0.f, 100.f, sfxValue, barTexture, handleTexture, 60.f);

	InitTutorialPopup();
}

void PauseMenuUpdate() {
	for (int i = 0; i < buttons.size(); i++) {
		UpdateButton(&buttons[i]);
	}

	UpdateSlider(&musicSlider);
	UpdateSlider(&sfxSlider);

	UpdateTutorialPopup();
}

void DrawPauseMenu() {
	if (paused) {
		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		AEGfxSetColorToMultiply(0.0f, 0.0f, 0.0f, 0.8f);
		AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
		AEGfxSetBlendMode(AE_GFX_BM_BLEND);

		AEGfxSetTransform(fadeBox.transform.m);
		AEGfxMeshDraw(fadeBox.boxMesh, AE_GFX_MDM_TRIANGLES);

		for (int i = 0; i < boxes.size(); i++) {
			DrawBox(&boxes[i]);
		}

		for (int i = 0; i < buttons.size(); i++) {
			DrawButton(&buttons[i], textFont);
		}

		SliderDraw(&musicSlider);
		SliderDraw(&sfxSlider);

		AEGfxPrint(textFont, "SETTINGS", -0.17f, 0.65f, 2.f, 0.f, 0.f, 0.f, 1.f);

		AEGfxPrint(textFont, "MUSIC VOLUME", -0.49f, 0.24f, 1.2f, 0.f, 0.f, 0.f, 1.f);
		AEGfxPrint(textFont, "SFX VOLUME", 0.21f, 0.24f, 1.2f, 0.f, 0.f, 0.f, 1.f);
	}

	DrawTutorialPopup();
}

void PauseExit() {
	for (Box& box : boxes) {
		FreeBox(&box);
	}

	FreeBox(&fadeBox);

	for (Button& button : buttons) {
		FreeButton(&button);
	}

	for (AEGfxTexture*& texture : textures) {
		AEGfxTextureUnload(texture);
		texture = nullptr;
	}

	FreeSlider(&musicSlider);
	FreeSlider(&sfxSlider);

	AEGfxDestroyFont(textFont);

	buttons.clear();
	boxes.clear();
	textures.clear();

	HidePrompt();

	ExitTutorialPopup();
}