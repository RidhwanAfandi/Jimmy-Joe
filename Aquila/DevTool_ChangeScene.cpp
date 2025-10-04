/******************************************************************************/
/*!
\file		DevTool_ChangeScene.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	TBD
\brief		Simple tool to change scene according to key pressed.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#include <AEEngine.h>
#include <iostream>
#include <map>

#include "GameStateList.h"
#include "GameStateManager.h"

void CheckSceneChange() {

    // Map keys to scenes
    std::map<int, int> keyToSceneMap = {
        {AEVK_1, GS_MAINMENU},
        {AEVK_2, GS_GAME},
        {AEVK_8, GS_GAME2},
        {AEVK_3, GS_CREDITS},
        {AEVK_4, GS_LOGO},
        {AEVK_5, GS_LEADERBOARD},
        {AEVK_6, GS_RESTART},
        {AEVK_7, GS_QUIT}
    };

    for (const auto& keyScenePair : keyToSceneMap) {
        if (AEInputCheckTriggered(static_cast<u8>(keyScenePair.first))) {
            std::cout << "Scene changing to: " << keyScenePair.second << std::endl;
            gGameStateNext = keyScenePair.second;
            break;
        }
    }
}