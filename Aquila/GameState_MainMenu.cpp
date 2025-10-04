/******************************************************************************/
/*!
\file		GameState_MainMenu.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	TBD
\brief		TBD

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#include <AEEngine.h>
#include <vector>
#include <iostream>

#include "GameStateManager.h"
#include "UIButton.h"
#include "PauseMenu.h"
#include "UIBox.h"
#include "Main.h"
#include "UISliderHandler.h"
#include "TutorialPopup.h"

// MAIN MENU STUFF
namespace {
	std::vector<Button> buttons;
	std::vector<AEGfxTexture*> textures;
	std::vector<Box> boxes;
	s8 textFont;
	bool showOptions;

	void StartGameOnClick() {
		gGameStateNext = GS_MODESELECT;
	}

	void CreditsOnClick() {
		gGameStateNext = GS_CREDITS;
	}

	void OptionsOnClick() {
		showOptions = true;

		for (Button& button : buttons) {
			button.active = false;
		}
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

	void ExitOnClick() {
		ShowPrompt();

		for (int i = 0; i < buttons.size(); i++) {
			buttons[i].active = false;
		}

		confirmPrompt.yesButton.onButtonClick = []() {
			gGameStateNext = GS_QUIT;

			for (int i = 0; i < buttons.size(); i++) {
				buttons[i].active = true;
			}
			};

		confirmPrompt.noButton.onButtonClick = []() {
			HidePrompt();

			for (int i = 0; i < buttons.size(); i++) {
				buttons[i].active = true;
			}
			};
	}

	void TrophyOnClick() {
		gGameStateNext = GS_LEADERBOARD;
	}

}

// OPTIONS MENU
namespace {

	// REPLACE WITH REAL VOLUME
	float musicValue = 30.f;
	float sfxValue = 30.f;

	std::vector<Button> optionButtons;
	std::vector<Box> optionBoxes;

	Box fadeBox;
	std::vector<AEGfxTexture*> optionTextures;

	Slider musicSlider;
	Slider sfxSlider;

	void CloseOnClick() {
		showOptions = false;

		for (Button& button : buttons) {
			button.active = true;
		}
	}

	void InitOptionsMenu() {
		showOptions = false;

		AEGfxTexture* buttonTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_beige.png");
		AEGfxTexture* buttonClickedTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_beige_pressed.png");
		AEGfxTexture* buttonRoundTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonRound_beige.png");
		AEGfxTexture* barTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/barBack_horizontalMid.png");
		AEGfxTexture* handleTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonRound_grey.png");
		AEGfxTexture* boxTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/panelInset_beigeLight.png");

		optionTextures.push_back(buttonTexture);
		optionTextures.push_back(buttonClickedTexture);
		optionTextures.push_back(buttonRoundTexture);
		optionTextures.push_back(boxTexture);
		optionTextures.push_back(barTexture);
		optionTextures.push_back(handleTexture);
		
		Button closeOptionsButton = InitButton(0.f, -300.f, 420.f, 100.f, buttonTexture, CloseOnClick, RECTANGLE, buttonClickedTexture, "RETURN TO MAIN MENU", 1.1f, -0.235f, -0.68f, { 0.0f, 0.0f, 0.0f, 1.f });

		optionButtons.push_back(closeOptionsButton);

		Box pauseBackground = InitBox(0, 0, 1300, 800, boxTexture);
		optionBoxes.push_back(pauseBackground);

		fadeBox = InitBox(0, 0, 1600, 900);

		musicSlider = InitSlider(-270.f, 0.f, 350.f, 35.f, 0.f, 100.f, musicValue, barTexture, handleTexture, 60.f);
		sfxSlider = InitSlider(270.f, 0.f, 350.f, 35.f, 0.f, 100.f, sfxValue, barTexture, handleTexture, 60.f);
	}

	void OptionsMenuUpdate() {
		if (showOptions) {
			for (int i = 0; i < optionButtons.size(); i++) {
				UpdateButton(&optionButtons[i]);
			}

			UpdateSlider(&musicSlider);
			UpdateSlider(&sfxSlider);
		}
	}

	void DrawOptionsMenu() {
		if (showOptions) {
			AEGfxSetRenderMode(AE_GFX_RM_COLOR);
			AEGfxSetColorToMultiply(0.0f, 0.0f, 0.0f, 0.8f);
			AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
			AEGfxSetBlendMode(AE_GFX_BM_BLEND);

			AEGfxSetTransform(fadeBox.transform.m);
			AEGfxMeshDraw(fadeBox.boxMesh, AE_GFX_MDM_TRIANGLES);

			for (int i = 0; i < optionBoxes.size(); i++) {
				DrawBox(&optionBoxes[i]);
			}

			for (int i = 0; i < optionButtons.size(); i++) {
				DrawButton(&optionButtons[i], textFont);
			}

			SliderDraw(&musicSlider);
			SliderDraw(&sfxSlider);

			AEGfxPrint(textFont, "OPTIONS", -0.14f, 0.65f, 2.f, 0.f, 0.f, 0.f, 1.f);

			AEGfxPrint(textFont, "MUSIC VOLUME", -0.49f, 0.24f, 1.2f, 0.f, 0.f, 0.f, 1.f);
			AEGfxPrint(textFont, "SFX VOLUME", 0.21f, 0.24f, 1.2f, 0.f, 0.f, 0.f, 1.f);
		}
		else {
			for (Button& button : optionButtons)
			// Update button clicked animation
			if (button.isClicked) {
				button.clickTime += (float)AEFrameRateControllerGetFrameTime();
				if (button.clickTime >= 0.1f) {
					button.buttonCurrentTexture = button.buttonDefaultTexture;
					button.isClicked = false;
				}
			}
		}
	}

	void OptionsMenuExit() {
		for (Box& box : optionBoxes) {
			FreeBox(&box);
		}

		FreeBox(&fadeBox);

		for (Button& button : optionButtons) {
			FreeButton(&button);
		}

		for (AEGfxTexture*& texture : optionTextures) {
			AEGfxTextureUnload(texture);
			texture = nullptr;
		}

		FreeSlider(&musicSlider);
		FreeSlider(&sfxSlider);

		optionButtons.clear();
		optionBoxes.clear();
		optionTextures.clear();
	}
}

bool MainMenuLoad() {
	return true;
}

void MainMenuStart() {
	AEGfxTexture* gameLogoTexture = AEGfxTextureLoad("Assets/Logo.png");
	AEGfxTexture* buttonTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_beige.png");
	AEGfxTexture* buttonClickedTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_beige_pressed.png");
	AEGfxTexture* trophyButtonTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonTrophy_beige.png");
	textFont = AEGfxCreateFont("Assets/liberation-mono.ttf", 30);

	textures.push_back(gameLogoTexture);
	textures.push_back(buttonTexture);
	textures.push_back(buttonClickedTexture);
	textures.push_back(trophyButtonTexture);

	Box gameLogo = InitBox(0.0f, 270.f, 1000.f, 400.f, gameLogoTexture);

	boxes.push_back(gameLogo);

	Button startButton = InitButton(0.f, 0.f, 240.f, 100.f, buttonTexture, StartGameOnClick, RECTANGLE, buttonClickedTexture, "START GAME", 1.2f, -0.135f, -0.02f);
	//Button startSinglePlayer = InitButton(-150.f, 0.f, 240.f, 100.f, buttonTexture, StartGameOnClick, RECTANGLE, buttonClickedTexture, "1 PLAYER", 1.2f, -0.29f, -0.02f);
	//Button startCoop = InitButton(150.f, 0.f, 240.f, 100.f, buttonTexture, StartGame2OnClick, RECTANGLE, buttonClickedTexture, "2 PLAYER", 1.2f, 0.09f, -0.02f);
	Button optionsButton = InitButton(0.f, -120.f, 240.f, 100.f, buttonTexture, OptionsOnClick, RECTANGLE, buttonClickedTexture, "OPTIONS", 1.2f, -0.09f, -0.28f);
	Button creditsButton = InitButton(0.f, -240.f, 240.f, 100.f, buttonTexture, CreditsOnClick, RECTANGLE, buttonClickedTexture, "CREDITS", 1.2f, -0.09f, -0.55f);
	Button exitButton = InitButton(0.f, -360.f, 240.f, 100.f, buttonTexture, ExitOnClick, RECTANGLE, buttonClickedTexture, "QUIT GAME", 1.2f, -0.12f, -0.815f);

	Button tutorialButton = InitButton(660.f, 380.f, 240.f, 100.f, buttonTexture, TutorialOnClick, RECTANGLE, buttonClickedTexture, "HOW TO PLAY", 1.1f, 0.69f, 0.83f);

	Button trophyButton = InitButton(-740.f, 390.f, 90.f, 90.f, trophyButtonTexture, TrophyOnClick, CIRCLE);

	buttons.push_back(startButton);
	//buttons.push_back(startSinglePlayer);
	//buttons.push_back(startCoop);
	buttons.push_back(optionsButton);
	buttons.push_back(creditsButton);
	buttons.push_back(exitButton);
	buttons.push_back(tutorialButton);
	buttons.push_back(trophyButton);

	InitOptionsMenu();
	InitTutorialPopup();
}

void MainMenuUpdate() {
	for (int i = 0; i < buttons.size(); i++) {
		UpdateButton(&buttons[i]);
	}

	OptionsMenuUpdate();
	UpdateTutorialPopup();
}

void MainMenuDraw() {
	AEGfxSetBackgroundColor(98.0f / 255.0f, 220.0f / 255.0f, 208.0f / 255.0f);

	for (Box& box : boxes) {
		DrawBox(&box);
	}

	for (int i = 0; i < buttons.size(); i++) {
		DrawButton(&buttons[i], textFont);
	}

	DrawOptionsMenu();
	DrawTutorialPopup();
}

void MainMenuExit() {
	for (Box& box : boxes) {
		FreeBox(&box);
	}

	for (Button& button : buttons) {
		FreeButton(&button);
	}

	for (AEGfxTexture*& texture : textures) {
		AEGfxTextureUnload(texture);
		texture = nullptr;
	}

	AEGfxDestroyFont(textFont);

	buttons.clear();
	boxes.clear();
	textures.clear();

	OptionsMenuExit();
	ExitTutorialPopup();
}