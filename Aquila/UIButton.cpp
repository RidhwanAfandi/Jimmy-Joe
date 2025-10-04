/******************************************************************************/
/*!
\file		UIButton.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	TBD
\brief		TBD

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#include <iostream>

#include "UIButton.h"

namespace {
	int IsSquareClicked(float areaCenterX, float areaCenterY, float areaWidth, float areaHeight, float clickX, float clickY)
	{
		// Get rectangle top left x and y coordinates.
		float areaTopLeftX = areaCenterX - areaWidth / 2;
		float areaTopLeftY = areaCenterY + areaHeight / 2;

		// Get rectangle bottom right x and y coordinates.
		float areaBottomRightX = areaCenterX + areaWidth / 2;
		float areaBottomRightY = areaCenterY - areaHeight / 2;

		// Check if mouse click is within rectangle.
		if (clickX > areaTopLeftX && clickX < areaBottomRightX && clickY < areaTopLeftY && clickY > areaBottomRightY)
		{
			return 1;
		}
		else
		{
			return 0;
		}
	}

	int IsCircleClicked(float circleCenterX, float circleCenterY, float diameter, float clickX, float clickY) {

		// Get vectors X and Y for mouse click.
		float vectorX = circleCenterX - clickX;
		float vectorY = circleCenterY - clickY;

		// Get distance squared.
		float distanceSquared = vectorX * vectorX + vectorY * vectorY;

		// Get radius squared.
		float radiusSquared = (diameter / 2) * (diameter / 2);

		// Check if distance squared is smaller than radius squared.
		if (distanceSquared < radiusSquared) {
			return 1;
		}
		else {
			return 0;
		}
	}
}

/// <summary>
/// Init a button with bare minimum variables allowed.
/// </summary>
Button InitButton(
	float positionX,
	float positionY,
	float scaleX,
	float scaleY,
	AEGfxTexture* buttonDefaultTexture,
	OnButtonClick functionOnClick,
	buttonType type,
	AEGfxTexture* buttonClickedTexture,
	std::string buttonTextString,
	float buttonTextScale,
	float buttonTextPosX,
	float buttonTextPosY,
	//RGBA buttonColor,
	RGBA textColor,
	bool active) {
	Button button;

	button.type = type;
	button.textColor = textColor;

	button.buttonDefaultTexture = buttonDefaultTexture;
	button.onButtonClick = functionOnClick;

	button.buttonClickedTexture = buttonClickedTexture;
	button.buttonCurrentTexture = buttonDefaultTexture;

	ButtonText buttonText;
	buttonText.text = buttonTextString;
	buttonText.position.x = buttonTextPosX;
	buttonText.position.y = buttonTextPosY;
	buttonText.scale = buttonTextScale;

	button.buttonWidth = scaleX;
	button.buttonHeight = scaleY;

	button.buttonText = buttonText;

	button.isClicked = false;

	button.active = active;

	AEVec2 position;
	AEVec2 scale;

	AEVec2Set(&position, positionX, positionY);
	AEVec2Set(&scale, scaleX, scaleY);

	button.buttonPosition = position;

	AEMtx33 scaleM = { 0 };
	AEMtx33Scale(&scaleM, scale.x, scale.y);

	AEMtx33 rotate = { 0 };
	AEMtx33Identity(&rotate);

	AEMtx33 translate = { 0 };
	AEMtx33Trans(&translate, position.x, position.y);

	AEMtx33 trasnform = { 0 };

	AEMtx33Concat(&trasnform, &rotate, &scaleM);
	AEMtx33Concat(&trasnform, &translate, &trasnform);

	button.transform = trasnform;

	AEGfxMeshStart();

	AEGfxTriAdd(
		-0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);

	AEGfxTriAdd(
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
	button.buttonMesh = AEGfxMeshEnd();

	return button;
}

/// <summary>
/// Update button logic. Checks if button is clicked, runs button function if yes.
/// </summary>
void UpdateButton(Button* button) {

	if (AEInputCheckTriggered(AEVK_LBUTTON) && button->active) {
		s32 mousePosX, mousePosY;
		AEInputGetCursorPosition(&mousePosX, &mousePosY);

		float worldX = mousePosX - AEGfxGetWindowWidth() / 2.0f;
		float worldY = AEGfxGetWindowHeight() / 2.0f - mousePosY;

		// If button is clicked
		if (button->type == RECTANGLE && IsSquareClicked(button->buttonPosition.x, button->buttonPosition.y, button->buttonWidth, button->buttonHeight, worldX, worldY)
			|| button->type == CIRCLE && IsCircleClicked(button->buttonPosition.x, button->buttonPosition.y, button->buttonWidth, worldX, worldY)) {

			// Run button function
			if (button->onButtonClick) {
				button->onButtonClick(); 
			}

			// If there is a button clicked texture, use it
			if (button->buttonClickedTexture != nullptr) {
				button->buttonCurrentTexture = button->buttonClickedTexture;
			}

			// Button is clicked, start button clicked animation
			button->isClicked = true;
			button->clickTime = 0.0f; 
		}
	}
}


void DrawButton(Button* button, s8 font) {

	// Update button clicked animation
	if (button->isClicked) {
		button->clickTime += (float)AEFrameRateControllerGetFrameTime();
		if (button->clickTime >= 0.1f) {
			button->buttonCurrentTexture = button->buttonDefaultTexture;
			button->isClicked = false;
		}
	}

	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
	AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
	AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);
	AEGfxSetTransparency(1.0f);

	AEGfxTextureSet(button->buttonCurrentTexture, 0, 0);
	AEGfxSetTransform(button->transform.m);
	AEGfxMeshDraw(button->buttonMesh, AE_GFX_MDM_TRIANGLES);

	if (button->buttonText.text != "" && font != NULL) {
		AEGfxSetBlendMode(AE_GFX_BM_BLEND);

		// Check if color was specified, draw with specified color if yes
		if (button->textColor.R == 9.0f) {
			AEGfxPrint(font, button->buttonText.text.c_str(), button->buttonText.position.x, button->buttonText.position.y, button->buttonText.scale, 1.f, 1.f, 1.f, 1.f);
		}
		else {
			AEGfxPrint(font, button->buttonText.text.c_str(), button->buttonText.position.x, button->buttonText.position.y, button->buttonText.scale, button->textColor.R, button->textColor.G, button->textColor.B, button->textColor.A);
		}
	}
 }

void FreeButton(Button* button) {
	if (button->buttonMesh)
	{
		AEGfxMeshFree(button->buttonMesh);
		button->buttonMesh = nullptr;
	}
}