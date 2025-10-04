/******************************************************************************/
/*!
\file		DevTool_UI.h
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	2024-04-09
\brief		Tool to help with creating UI. Enables spawning of boxes and texts to move around,
			along with UI textures loaded in to choose for boxes.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
/******************************************************************************/

#pragma once

#include <AEEngine.h>
#include <vector>
#include <iostream>
#include <algorithm> 

void InitAssets();
void DevToolsUIUpdate();
void FreeAssets();

void SpawnBox();

void ChangeBoxSize();
void CycleSelectedBoxTexture();
void CycleSelectedBox();
void MoveSelectedBox();

void DrawBoxes();
void DestroyCurrentBox();

void CreateText(const std::string& content, float x, float y, float scale);
void CycleText();
void DrawTexts();