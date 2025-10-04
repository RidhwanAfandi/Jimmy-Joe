#include <AEEngine.h>
#include <vector>
#include <iostream>

#include "GameState_ModeSelect.h"
#include "GameStateManager.h"
#include "UIButton.h"
#include "PauseMenu.h"
#include "UIBox.h"
#include "Main.h"
#include "UISliderHandler.h"
#include "TutorialPopup.h"


std::vector<Button> buttons;
std::vector<AEGfxTexture*> textures;
std::vector<Box> boxes;
s8 textFont;



void StartGameSingleOnClick() {
	gGameStateNext = GS_GAME;
}

void StartGameCoopOnClick() {
	gGameStateNext = GS_GAME2;
}

void MainMenuOnClick() {
	gGameStateNext = GS_MAINMENU;
}

bool ModeSelectLoad()
{
	return true;
}
void ModeSelectStart()
{

	AEGfxTexture* gameLogoTexture = AEGfxTextureLoad("Assets/Logo.png");
	AEGfxTexture* buttonTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_beige.png");
	AEGfxTexture* buttonClickedTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_beige_pressed.png");
	textFont = AEGfxCreateFont("Assets/liberation-mono.ttf", 30);

	textures.push_back(gameLogoTexture);
	textures.push_back(buttonTexture);
	textures.push_back(buttonClickedTexture);

	Box gameLogo = InitBox(0.0f, 270.f, 1000.f, 400.f, gameLogoTexture);

	boxes.push_back(gameLogo);

	Button startSingleButton = InitButton(0.f, 0.f, 240.f, 100.f, buttonTexture, StartGameSingleOnClick, RECTANGLE, buttonClickedTexture, "1 PLAYER", 1.2f, -0.11f, -0.02f);
	Button startCoopButton = InitButton(0.f, -120.f, 240.f, 100.f, buttonTexture, StartGameCoopOnClick, RECTANGLE, buttonClickedTexture, "2 PLAYER", 1.2f, -0.11f, -0.28f);
	Button exitToMenuButton = InitButton(0.f, -360.f, 240.f, 100.f, buttonTexture, MainMenuOnClick, RECTANGLE, buttonClickedTexture, "MAIN MENU", 1.2f, -0.12f, -0.815f);
	buttons.push_back(startSingleButton);
	buttons.push_back(startCoopButton);
	buttons.push_back(exitToMenuButton);
}
void ModeSelectUpdate()
{
	for (int i = 0; i < buttons.size(); i++) {
		UpdateButton(&buttons[i]);
	}
}
void ModeSelectDraw()
{
	AEGfxSetBackgroundColor(98.0f / 255.0f, 220.0f / 255.0f, 208.0f / 255.0f);

	for (Box& box : boxes) {
		DrawBox(&box);
	}

	for (int i = 0; i < buttons.size(); i++) {
		DrawButton(&buttons[i], textFont);
	}
}
void ModeSelectExit()
{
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

}