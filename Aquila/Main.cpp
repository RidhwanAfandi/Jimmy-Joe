/******************************************************************************/
/*!
\file		Main.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	February 20, 2024
\brief		Main script that runs the entire game using game loop and GSM.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#include <crtdbg.h> // To check for memory leaks
#include "AEEngine.h"
#include "Main.h"
#include "GameStateManager.h"
#include "GameStateList.h"
#include "Tiles.h"
#include "PauseMenu.h"
#include "UIConfirmPrompt.h"
#include "SoundManager.h"

#include <iostream>

#include "GameState_Leaderboard.h"

// Might wanna remove when shipping.
#ifdef _DEBUG
#include "GameState_DevTools.h"
#endif

// Commented out since we are using AE for get dt. But g_appTime might be necessary soon so it stays for now.
//float	 g_dt;
//double g_appTime;

// To check if game is paused
bool gamePaused = false;

// Global confirm prompt for double confirming any destructive actions
ConfirmPrompt confirmPrompt;

/// <summary>
/// Main Script that runs the entire game. Uses GSM to help manage the game state and loop.
/// </summary>
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow) {

    #if defined(DEBUG) | defined(_DEBUG)
        _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    #endif
    //_CrtSetBreakAlloc(983);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);


    AESysInit(hInstance, nCmdShow, WINDOWSIZE_X, WINDOWSIZE_Y, 1, 60, true, NULL);
    AESysSetWindowTitle("Jimmy Joe");
    AESysReset();
    GameStateManagerStart(GS_LOGO);

    confirmPrompt = InitConfirmPrompt();
    submitScore = false;

    LoadAudio();
    PlayAudio(BackGround);

    while (gGameStateCurr != GS_QUIT) {
        AESysReset();

        if (gGameStateCurr != GS_RESTART) {
            GameStateManagerUpdate();
        }
        else {
            gGameStateNext = gGameStateCurr = gGameStatePrev;
            HidePrompt();
        }

        // New loading phase
        bool loadedSuccessfully = false;
        if (GameStateLoad) 
        {
            AESysFrameStart();
            loadedSuccessfully = GameStateLoad();
            AESysFrameEnd();
        }

        if (loadedSuccessfully) {
            GameStateStart(); // Start the game state only if loading was successful

            while (gGameStateCurr == gGameStateNext) {
                AESysFrameStart();
                // If not paused, update game like normal
                GameStateUpdate();
                // If confirm prompt is required, stop game until prompt is closed
                if (confirmPrompt.showPrompt) {
                    PromptUpdate(&confirmPrompt);
                }
                // Else, game is paused, update pause menu
                else if (paused){
                    PauseMenuUpdate();
                }

                GameStateDraw(); // Draw the game state

                DrawPauseMenu();
                DrawPrompt(&confirmPrompt);

                AESysFrameEnd();

                //printf("current score: %f\n", currentScore);

                if ((AESysDoesWindowExist() == false))
                    gGameStateNext = GS_QUIT;
                //if ((AEInputCheckTriggered(AEVK_ESCAPE) && gGameStateCurr != GS_LOGO)) {
                //    gGameStateNext = GS_MAINMENU;
                //}

#ifdef _DEBUG
                if (AEInputCheckTriggered(AEVK_F11)) {
                    gGameStateNext = GS_DEVTOOLS;
                    std::cout << "Dev tools enabled.\n";
                }
#endif
            }

            GameStateExit(); // Exit the current game state
        }
        else {
            // Handle the case where loading is not successful, if necessary
        }

        gGameStatePrev = gGameStateCurr;
        gGameStateCurr = gGameStateNext;
    }

    UnloadAudio();
    FreePrompt(&confirmPrompt);
    AESysExit();
}
