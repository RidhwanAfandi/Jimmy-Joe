#include <AEEngine.h>
#include <vector>

#include "UIBox.h"
#include "UIButton.h"

bool showTutorial;

namespace {
	Button closeButton;

	Box fadeBox;

	Box tutorialImage;

	std::vector<AEGfxTexture*> textures;

	s8 textFont;
}

void ChangeCloseButtonOnClick(OnButtonClick newOnClick) {
	closeButton.onButtonClick = newOnClick;
}

void InitTutorialPopup() {
	AEGfxTexture* tutorialImageTexture = AEGfxTextureLoad("Assets/Tutorial.png");
	AEGfxTexture* buttonTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_beige.png");
	AEGfxTexture* buttonClickedTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_beige_pressed.png");

	textFont = AEGfxCreateFont("Assets/liberation-mono.ttf", 30);

	textures.push_back(buttonTexture);
	textures.push_back(buttonClickedTexture);
	textures.push_back(tutorialImageTexture);

	fadeBox = InitBox(0.0f, 0.f, static_cast<float>(AEGfxGetWindowWidth()), static_cast<float>(AEGfxGetWindowHeight()));
	tutorialImage = InitBox(0.f, 0.f, static_cast<float>(AEGfxGetWindowWidth()) - 200.f, static_cast<float>(AEGfxGetWindowHeight()) - 200.f, tutorialImageTexture);

	OnButtonClick closeOnClick;

	closeButton = InitButton(0.f, -240.f, 240.f, 100.f, buttonTexture, closeOnClick, RECTANGLE, buttonClickedTexture, "RETURN", 1.3f, -0.085f, -0.55f);

	showTutorial = false;
}

void UpdateTutorialPopup() {
	if (showTutorial) {
		UpdateButton(&closeButton);
	}
}

void DrawTutorialPopup() {
	if (showTutorial) {
		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		AEGfxSetColorToMultiply(0.0f, 0.0f, 0.0f, 0.8f);
		AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
		AEGfxSetBlendMode(AE_GFX_BM_BLEND);

		AEGfxSetTransform(fadeBox.transform.m);
		AEGfxMeshDraw(fadeBox.boxMesh, AE_GFX_MDM_TRIANGLES);

		DrawBox(&tutorialImage);

		AEGfxPrint(textFont, "WASD TO MOVE. Q/E TO ROTATE CAMERA.", -0.57f, 0.45f, 1.5f, 0.f, 0.f, 0.f, 1.f);

		DrawButton(&closeButton, textFont);
	}
	else {
		if (closeButton.isClicked) {
			closeButton.clickTime += (float)AEFrameRateControllerGetFrameTime();
			if (closeButton.clickTime >= 0.1f) {
				closeButton.buttonCurrentTexture = closeButton.buttonDefaultTexture;
				closeButton.isClicked = false;
			}
		}
	}
}

void ExitTutorialPopup() {
	FreeButton(&closeButton);
	FreeBox(&fadeBox);
	FreeBox(&tutorialImage);
	for (AEGfxTexture*& texture : textures) {
		AEGfxTextureUnload(texture);
		texture = nullptr;
	}

	AEGfxDestroyFont(textFont);

	textures.clear();
}