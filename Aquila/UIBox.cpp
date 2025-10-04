/******************************************************************************/
/*!
\file		UIBox.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	February 20, 2024
\brief		TBD

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#include "UIBox.h"

Box InitBox(float positionX, float positionY, float width, float height, AEGfxTexture* texture) {
	Box box;

	AEMtx33 scale = { 0 }, rotate = { 0 }, translate = { 0 }, transform = { 0 };
	AEMtx33Scale(&scale, width, height);
	AEMtx33Identity(&rotate);
	AEMtx33Trans(&translate, positionX, positionY);

	AEMtx33Concat(&transform, &rotate, &scale);
	AEMtx33Concat(&transform, &translate, &transform);

	box.transform = transform;

	if (texture != nullptr)
		box.boxTexture = texture;

	AEGfxMeshStart();
	AEGfxTriAdd(
		-0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
	AEGfxTriAdd(
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
	box.boxMesh = AEGfxMeshEnd();

	return box;
}

void DrawBox(Box* box) {

	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
	AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
	AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);
	AEGfxSetTransparency(1.0f);

	if (box->boxTexture != nullptr)
		AEGfxTextureSet(box->boxTexture, 0, 0);

	AEGfxSetTransform(box->transform.m);
	AEGfxMeshDraw(box->boxMesh, AE_GFX_MDM_TRIANGLES);
}

void FreeBox(Box* box) {
	AEGfxMeshFree(box->boxMesh);
	box->boxMesh = nullptr;
}