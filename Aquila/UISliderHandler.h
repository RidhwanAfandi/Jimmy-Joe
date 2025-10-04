#pragma once

#include <AEEngine.h>

struct Slider {
	// Position of the slider
	AEVec2 position;

	// Size of slider bar
	AEVec2 size;

	// Value min and max
	AEVec2 valueRange;

	float currentValue;

	AEGfxTexture* barTexture;
	AEGfxTexture* handleTexture;

	AEGfxVertexList* barMesh;
	AEGfxVertexList* handleMesh;

	// Size of handle, the draggable component
	AEVec2 handleSize;
	AEVec2 handlePosition;

	bool dragging;
};

Slider InitSlider(float positionX, float positionY, float width, float height, float minValue, float maxValue, float currentValue, AEGfxTexture* barTexture, AEGfxTexture* handleTexture, float handleWidth);
void UpdateSlider(Slider* slider);
void SliderDraw(Slider* slider);
void FreeSlider(Slider* slider);