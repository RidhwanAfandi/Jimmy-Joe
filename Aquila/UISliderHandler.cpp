#include "UISliderHandler.h"

namespace{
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


Slider InitSlider(float positionX, float positionY, float width, float height, float minValue, float maxValue, float currentValue, AEGfxTexture* barTexture, AEGfxTexture* handleTexture, float handleWidth) {

	Slider slider;

	AEVec2Set(&slider.position, positionX, positionY);
	AEVec2Set(&slider.size, width, height);
	AEVec2Set(&slider.valueRange, minValue, maxValue);

	slider.currentValue = currentValue;

	slider.barTexture = barTexture;
	slider.handleTexture = handleTexture;

	slider.dragging = false;

	AEVec2Set(&slider.handleSize, handleWidth, handleWidth);
	AEVec2Set(&slider.handlePosition, positionX, positionY);

	AEGfxMeshStart();
	AEGfxTriAdd(
		-0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
	AEGfxTriAdd(
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
	slider.barMesh = AEGfxMeshEnd();

	AEGfxMeshStart();
	AEGfxTriAdd(
		-0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
	AEGfxTriAdd(
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
	slider.handleMesh = AEGfxMeshEnd();

	return slider;
}

void UpdateSlider(Slider* slider) {
	// Get mouse position
	s32 mousePosX, mousePosY;
	AEInputGetCursorPosition(&mousePosX, &mousePosY);

	float worldX = mousePosX - AEGfxGetWindowWidth() / 2.0f;
	float worldY = AEGfxGetWindowHeight() / 2.0f - mousePosY;

	// Check if mouse is over the handle
	bool mouseOverHandle = IsCircleClicked(slider->handlePosition.x, slider->handlePosition.y, slider->handleSize.x, worldX, worldY);

	// Check for mouse click
	if (AEInputCheckTriggered(AEVK_LBUTTON) && mouseOverHandle) {
		slider->dragging = true;
	}
	if (AEInputCheckReleased(AEVK_LBUTTON)) {
		slider->dragging = false;
	}

	// Update handle position and slider value if dragging
	if (slider->dragging) {
		// Calculate the new position of the handle within the slider bounds
		float newX = worldX;
		newX = max(newX, slider->position.x - slider->size.x * 0.5f);
		newX = min(newX, slider->position.x + slider->size.x * 0.5f);

		slider->handlePosition.x = newX;

		// Update slider value based on handle position
		float normalizedPosition = (slider->handlePosition.x - (slider->position.x - slider->size.x * 0.5f)) / slider->size.x;
		slider->currentValue = slider->valueRange.x + normalizedPosition * (slider->valueRange.y - slider->valueRange.x);
	}
}


void SliderDraw(Slider* slider) {

	// Draw slider
	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
	AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
	AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);

	AEMtx33 scale = { 0 }, rotate = { 0 }, translate = { 0 }, transform = { 0 };
	AEMtx33Scale(&scale, slider->size.x, slider->size.y);

	AEMtx33Identity(&rotate);

	AEMtx33Trans(&translate, slider->position.x, slider->position.y);

	AEMtx33Concat(&transform, &rotate, &scale);
	AEMtx33Concat(&transform, &translate, &transform);

	AEGfxTextureSet(slider->barTexture, 0, 0);
	AEGfxSetTransform(transform.m);
	AEGfxMeshDraw(slider->barMesh, AE_GFX_MDM_TRIANGLES);

	// Draw handle
	scale = { 0 }, rotate = { 0 }, translate = { 0 }, transform = { 0 };

	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
	AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
	AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);

	AEMtx33Scale(&scale, slider->handleSize.x, slider->handleSize.y);

	AEMtx33Identity(&rotate);

	AEMtx33Trans(&translate, slider->handlePosition.x, slider->handlePosition.y);

	AEMtx33Concat(&transform, &rotate, &scale);
	AEMtx33Concat(&transform, &translate, &transform);

	AEGfxTextureSet(slider->handleTexture, 0, 0);
	AEGfxSetTransform(transform.m);
	AEGfxMeshDraw(slider->handleMesh, AE_GFX_MDM_TRIANGLES);
}

void FreeSlider(Slider* slider) {
	if (slider->barMesh != nullptr) {
		AEGfxMeshFree(slider->barMesh);
		slider->barMesh = nullptr;
	}

	if (slider->handleMesh != nullptr) {
		AEGfxMeshFree(slider->handleMesh);
		slider->handleMesh = nullptr;
	}
}