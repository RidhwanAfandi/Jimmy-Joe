/******************************************************************************/
/*!
\file		DevTool_UI.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	2024-03-09
\brief		Dev Tool - UI. Allows for easier creation of UI by letting user create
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
#include <vector>
#include <iostream>
#include <algorithm> 

namespace {

	struct Box {
		AEGfxVertexList* boxMesh;
		AEVec2 scale;
		AEVec2 position;
		/*AEVec2 rotate;*/
		AEMtx33 transform;
		AEGfxTexture* texture;
	};

	struct Text {
		std::string content;
		AEVec2 position{};
		float scale{};
	};


	std::vector<Box> boxes;

	Box* currentSelectedBox;

	AEGfxVertexList* boxMesh;

	std::vector<AEGfxTexture*> boxTextures;

	AEGfxTexture** currentSelectedBoxTexture;

	// Scale size for scaling up down box
	float scaleStep = 20.0f;

	// Step size for moving the box
	float moveStep = 20.0f;

	float textMoveStep = 0.02f;
	float textscaleStep = 0.02f;

	s8 font;

	std::vector<Text> texts;
	Text* currentSelectedText = nullptr;
}

/// <summary>
/// Create mesh and textures to use for boxes.
/// </summary>
void InitAssets() {

	AEGfxMeshStart();

	AEGfxTriAdd(
		-0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);

	AEGfxTriAdd(
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);

	boxMesh = AEGfxMeshEnd();

	boxTextures.push_back(AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_beige.png"));
	boxTextures.push_back(AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_blue.png"));
	boxTextures.push_back(AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_brown.png"));
	boxTextures.push_back(AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonLong_grey.png"));
	boxTextures.push_back(AEGfxTextureLoad("Assets/kenney_UI/PNG/panel_beige.png"));
	boxTextures.push_back(AEGfxTextureLoad("Assets/kenney_UI/PNG/panel_blue.png"));
	boxTextures.push_back(AEGfxTextureLoad("Assets/kenney_UI/PNG/panel_brown.png"));
	boxTextures.push_back(AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonSquare_beige.png"));
	boxTextures.push_back(AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonSquare_blue.png"));
	boxTextures.push_back(AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonRound_brown.png"));
	boxTextures.push_back(AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonRound_grey.png"));

	if (!currentSelectedBoxTexture) {
		currentSelectedBoxTexture = &boxTextures[0];
	}

	font = AEGfxCreateFont("Assets/liberation-mono.ttf", 30);
}

/// <summary>
/// Cycle through the textures for the current box.
/// </summary>
void CycleSelectedBoxTexture() {
	if (boxTextures.empty()) return;

	// Calculate the index of the current selected texture
	auto currentIndex = std::distance(boxTextures.begin(), std::find(boxTextures.begin(), boxTextures.end(), *currentSelectedBoxTexture));

	size_t nextIndex = (currentIndex + 1) % boxTextures.size();

	currentSelectedBoxTexture = &boxTextures[nextIndex];

	currentSelectedBox->texture = boxTextures[nextIndex];
}

/// <summary>
/// Free the used assets like mesh or texture.
/// </summary>
void FreeAssets() {
	AEGfxMeshFree(boxMesh);

	for (size_t i = 0; i < boxTextures.size(); ++i) {
		if (boxTextures[i] != nullptr) {
			AEGfxTextureUnload(boxTextures[i]);
			boxTextures[i] = nullptr;
		}
	}

	boxTextures.clear();
	boxes.clear();
	texts.clear();

	currentSelectedBox = nullptr;
	currentSelectedBoxTexture = nullptr;

	AEGfxDestroyFont(font);
}

/// <summary>
/// Spawn a box, basically init a box and add to vector.
/// </summary>
void SpawnBox() {
	Box box;
	AEVec2Set(&box.position, 0.f, 0.f);
	AEVec2Set(&box.scale, 100.f, 100.f);

	AEMtx33 scale = { 0 };
	AEMtx33Scale(&scale, box.scale.x, box.scale.y);

	AEMtx33 rotate = { 0 };
	AEMtx33Identity(&rotate);

	AEMtx33 translate = { 0 };
	AEMtx33Trans(&translate, box.position.x, box.position.y);

	AEMtx33Concat(&box.transform, &rotate, &scale);
	AEMtx33Concat(&box.transform, &translate, &box.transform);

	box.texture = *currentSelectedBoxTexture;

	boxes.push_back(box);
	currentSelectedBox = &boxes.back();
}

/// <summary>
/// Incrementally change the scale of the current selected box based on keyboard input.
/// </summary>
void ChangeBoxSize()
{
	// Recalculate the transform because the scale has changed
	AEMtx33 scale, rotate, translate;
	AEMtx33Scale(&scale, currentSelectedBox->scale.x, currentSelectedBox->scale.y);
	AEMtx33Identity(&rotate);
	AEMtx33Trans(&translate, currentSelectedBox->position.x, currentSelectedBox->position.y);

	AEMtx33Concat(&currentSelectedBox->transform, &rotate, &scale);
	AEMtx33Concat(&currentSelectedBox->transform, &translate, &currentSelectedBox->transform);

	std::cout << "Current box scale: " << currentSelectedBox->scale.x << ", " << currentSelectedBox->scale.y << "\n";
}


/// <summary>
/// Cycle through currently selected box.
/// </summary>
void CycleSelectedBox() {

	if (boxes.size() != 0) {
		// Find the currently selected box in the vector.
		ptrdiff_t currentIndex = currentSelectedBox - &boxes[0];
		ptrdiff_t nextIndex = (currentIndex + 1) % boxes.size();

		// Update currentSelectedBox to point to the next box.
		currentSelectedBox = &boxes[nextIndex];
	}
}

/// <summary>
/// Move selected box according to user input.
/// </summary>
void MoveSelectedBox() {

	// Recalculate transform
	AEMtx33 scale, rotate, translate;
	AEMtx33Scale(&scale, currentSelectedBox->scale.x, currentSelectedBox->scale.y);
	AEMtx33Identity(&rotate);
	AEMtx33Trans(&translate, currentSelectedBox->position.x, currentSelectedBox->position.y);

	AEMtx33Concat(&currentSelectedBox->transform, &rotate, &scale);
	AEMtx33Concat(&currentSelectedBox->transform, &translate, &currentSelectedBox->transform);

	std::cout << "Current box Position: " << currentSelectedBox->position.x << ", " << currentSelectedBox->position.y << "\n";
}

/// <summary>
/// Draw all boxes in vector
/// </summary>
void DrawBoxes() {
	for (int i = 0; i < boxes.size(); i++) {
		AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
		AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
		AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
		AEGfxSetBlendMode(AE_GFX_BM_BLEND);
		AEGfxSetTransparency(1.0f);

		AEGfxTextureSet(boxes[i].texture, 0, 0);
		AEGfxSetTransform(boxes[i].transform.m);
		AEGfxMeshDraw(boxMesh, AE_GFX_MDM_TRIANGLES);
	}
}

/// <summary>
/// Destroy currently selected box
/// </summary>
void DestroyCurrentBox() {

	// Find current selected box
	auto it = std::find_if(boxes.begin(), boxes.end(), [&](const Box& box) {
		return &box == currentSelectedBox;
		});

	// Check if the box was found
	if (it != boxes.end()) {
		// Erase the box from vector
		boxes.erase(it);

		currentSelectedBox = nullptr;
	}
	else {
		std::cout << "Selected box not found.\n";
	}
}

void CreateText(const std::string& content, float x, float y, float scale) {
	Text newText;
	newText.content = content;
	AEVec2Set(&newText.position, x, y);
	newText.scale = scale;

	texts.push_back(newText);
	currentSelectedText = &texts.back();
}

void CycleText() {
	if (texts.empty()) return;

	if (currentSelectedText != nullptr) {
		// Find the currently selected text's index
		ptrdiff_t currentIndex = currentSelectedText - &texts[0];
		ptrdiff_t nextIndex = (currentIndex + 1) % texts.size();

		// Update currentSelectedText to point to the next text
		currentSelectedText = &texts[nextIndex];
	}
	else {
		// If no text is currently selected, select the first text if available
		currentSelectedText = texts.empty() ? nullptr : &texts[0];
	}
}

void DrawTexts() {
	for (int i = 0; i < texts.size(); i++) {
		AEGfxPrint(font, texts[i].content.c_str(), texts[i].position.x, texts[i].position.y, texts[i].scale, 1.f, 1.f, 1.f, 1.f);
	}
}

void DevToolsUIUpdate() {

	// Increase/Decrease scale step
	if (AEInputCheckTriggered(AEVK_I)) {
		scaleStep += 10.f;
		textscaleStep += 0.005f;
	}
	else if (AEInputCheckTriggered(AEVK_U)) {
		scaleStep -= 10.f;
		textscaleStep -= 0.005f;
	}

	// Increase/Decrease move step
	if (AEInputCheckTriggered(AEVK_K)) {
		moveStep += 10.f;
		textMoveStep += 0.005f;
	}
	else if (AEInputCheckTriggered(AEVK_J)) {
		moveStep -= 10.f;
		textMoveStep -= 0.005f;
	}

	// Spawn box
	if (AEInputCheckTriggered(AEVK_X)) {
		SpawnBox();
	}

	// Cycle currently selected texture
	if (AEInputCheckTriggered(AEVK_V)) {
		CycleSelectedBoxTexture();
	}

	// Cycle currently selected box
	if (AEInputCheckTriggered(AEVK_C)) {
		CycleSelectedBox();
	}

	// Spawn text
	if (AEInputCheckTriggered(AEVK_G)) {
		CreateText("TEST", 0.f, 0.f, 1.f);
	}

	// Cycle text
	if (AEInputCheckTriggered(AEVK_T)) {
		CycleText();
	}

	// Move text
	if (currentSelectedText != nullptr && AEInputCheckCurr(AEVK_LSHIFT)) {
		// Adjust text position based on arrow key input
		if (AEInputCheckTriggered(AEVK_UP)) {
			currentSelectedText->position.y += textMoveStep;
			std::cout << "Text position: " << currentSelectedText->position.x << ", " << currentSelectedText->position.y << "\n";
		}
		if (AEInputCheckTriggered(AEVK_DOWN)) {
			currentSelectedText->position.y -= textMoveStep;
			std::cout << "Text position: " << currentSelectedText->position.x << ", " << currentSelectedText->position.y << "\n";
		}
		if (AEInputCheckTriggered(AEVK_LEFT)) {
			currentSelectedText->position.x -= textMoveStep;
			std::cout << "Text position: " << currentSelectedText->position.x << ", " << currentSelectedText->position.y << "\n";
		}
		if (AEInputCheckTriggered(AEVK_RIGHT)) {
			currentSelectedText->position.x += textMoveStep;
			std::cout << "Text position: " << currentSelectedText->position.x << ", " << currentSelectedText->position.y << "\n";
		}
	}
	// Scale up/down text
	else if (currentSelectedText != nullptr && AEInputCheckCurr(AEVK_LSHIFT)) {
		// Check for key presses to adjust scale
		if (AEInputCheckTriggered(AEVK_EQUAL))
		{
			currentSelectedText->scale += textscaleStep;
			std::cout << "Text scale: " << currentSelectedText->scale << "\n";
		}
		else if (AEInputCheckTriggered(AEVK_MINUS))
		{
			currentSelectedText->scale -= textscaleStep;
			std::cout << "Text scale: " << currentSelectedText->scale << "\n";
		}
	}
	// Move/scale/destroy boxes
	else if (currentSelectedBox != nullptr) {
		// Check for key presses to adjust scale
		if (AEInputCheckCurr(AEVK_Q) && AEInputCheckTriggered(AEVK_EQUAL))
		{
			currentSelectedBox->scale.x += scaleStep;
			ChangeBoxSize();
		}
		else if (AEInputCheckCurr(AEVK_W) && AEInputCheckTriggered(AEVK_EQUAL))
		{
			currentSelectedBox->scale.y += scaleStep;
			ChangeBoxSize();
		}
		else if (AEInputCheckCurr(AEVK_Q) && AEInputCheckTriggered(AEVK_MINUS))
		{
			currentSelectedBox->scale.x -= scaleStep;
			ChangeBoxSize();
		}
		else if (AEInputCheckCurr(AEVK_W) && AEInputCheckTriggered(AEVK_MINUS))
		{
			currentSelectedBox->scale.y -= scaleStep;
			ChangeBoxSize();
		}

		// Check for key presses to move box
		if (AEInputCheckTriggered(AEVK_UP)) {
			currentSelectedBox->position.y += moveStep;
			MoveSelectedBox();
		}
		if (AEInputCheckTriggered(AEVK_DOWN)) {
			currentSelectedBox->position.y -= moveStep;
			MoveSelectedBox();
		}
		if (AEInputCheckTriggered(AEVK_LEFT)) {
			currentSelectedBox->position.x -= moveStep;
			MoveSelectedBox();
		}
		if (AEInputCheckTriggered(AEVK_RIGHT)) {
			currentSelectedBox->position.x += moveStep;
			MoveSelectedBox();
		}

		// Destroy current box
		if (AEInputCheckTriggered(AEVK_B)) {
			DestroyCurrentBox();
		}
	}
}