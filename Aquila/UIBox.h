/******************************************************************************/
/*!
\file		UIBox.h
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

struct Box {
	AEGfxVertexList* boxMesh{};

	// used to track position
	AEMtx33 transform{};
	AEGfxTexture* boxTexture{};
};

Box InitBox(float positionX, float positionY, float width, float height, AEGfxTexture* texture = nullptr);
void DrawBox(Box* box);
void FreeBox(Box* box);