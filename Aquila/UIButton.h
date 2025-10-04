/******************************************************************************/
/*!
\file		UIButton.h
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
#include <AEEngine.h>
#include <string>
#include <functional>

typedef std::function<void()> OnButtonClick;

enum buttonType {
	NONE,
	CIRCLE,
	RECTANGLE
};

struct ButtonText {
	float scale{};
	AEVec2 position{};

	std::string text;
};

struct RGBA {
	float R;
	float G;
	float B;
	float A;
};

struct Button {

	buttonType type = NONE;

	AEGfxVertexList* buttonMesh{};

	// For checking if button is hovered/clicked
	float buttonWidth{};
	float buttonHeight{};
	AEVec2 buttonPosition{};

	// used to track button position
	AEMtx33 transform{};

	bool buttonHovered{};

	AEGfxTexture* buttonCurrentTexture{};
	AEGfxTexture* buttonDefaultTexture{};
	AEGfxTexture* buttonClickedTexture{};

	ButtonText buttonText{};

	OnButtonClick onButtonClick{};

	// To track time since button was clicked, for clicked animation
	float clickTime{};
	bool isClicked{};

	RGBA textColor{};

	bool active{};
};

// Default variables to allow for different types of buttons, such as no text buttons, round buttons, etc
Button InitButton(
	float positionX,
	float positionY,
	float scaleX,
	float scaleY,
	AEGfxTexture* buttonDefaultTexture,
	OnButtonClick functionOnClick,
	buttonType type = RECTANGLE,
	AEGfxTexture* buttonClickedTexture = nullptr,
	std::string buttonTextString = "",
	float buttonTextScale = 0.f,
	float buttonTextPosX = 0.f,
	float buttonTextPosY = 0.f,
	//RGBA buttonColor;
	RGBA textColor = {9.0f,9.0f,9.0f,9.0f},
	bool active = true);


void DrawButton(Button* button, s8 font = NULL);
void UpdateButton(Button* button);
void FreeButton(Button* button);