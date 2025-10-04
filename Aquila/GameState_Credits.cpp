/******************************************************************************/
/*!
\file		GameState_Credits.cpp
\author 	Yan Yu, y.yan, 2301213
\par    	email: y.yan@digipen.edu
\date   	TBD
\brief		TBD

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#include <AEEngine.h>
#include <string>
#include "GameStateManager.h"

namespace {
    struct CreditsText
    {
        std::string textToWrite{};
        float fontSize{};
        std::string fontColor{};
        int xScreenPosition{};
        int yScreenPosition{};
        int movingYPosition{};
    };

    struct CreditsImage
    {
        std::string imageToDrawDirectory{};
        int xScreenPosition{};
        int yScreenPosition{};
        AEGfxTexture* imageToDraw{};
        int movingYPosition{};
    };

    CreditsText creditsText[31];
    CreditsImage creditsImage[2];

    AEGfxVertexList* imageMesh;
    s8 textFont;
    const float SCROLL_SPEED = 100.0f;
}

bool CreditsLoad() {
    return true;
}

void CreditsStart() {
    textFont = AEGfxCreateFont("Assets/liberation-mono.ttf", 30);

    creditsText[0] = { "Lead Programmer", 60.0f, "Yellow", 720, -2100, -2100 };
    creditsText[1] = { "Lucas Yee", 50.0f, "White", 720, -2160, -2160 };
    creditsText[2] = { "Programmer", 60.0f, "Yellow", 720, -2260, -2260 };
    creditsText[3] = { "Ernest Ho", 50.0f, "White", 720, -2320, -2320 };
    creditsText[4] = { "Level Programmer", 60.0f, "Yellow", 720, -2420, -2420 };
    creditsText[5] = { "Ridhwan", 50.0f, "White", 720, -2480, -2480 };
    creditsText[6] = { "UI, Art and Audio Lead", 60.0f, "Yellow", 720, -2580, -2580 };
    creditsText[7] = { "Yan Yu", 50.0f, "White", 720, -2640, -2640 };
    creditsText[8] = { "Faculty and Advisors", 80.0f, "Yellow", 720, -2920, -2920 };
    creditsText[9] = { "Design and Production", 60.0f, "Yellow", 720, -3020, -3020 };
    creditsText[10] = { "Cheng Ding Xiang", 50.0f, "White", 720, -3080, -3080 };
    creditsText[11] = { "Gerald Wong", 50.0f, "White", 720, -3140, -3140 };
    creditsText[12] = { "Art", 60.0f, "Yellow", 720, -3240, -3240 };
    creditsText[13] = { "Cheng Ding Xiang", 50.0f, "White", 720, -3300, -3300 };
    creditsText[14] = { "Gerald Wong", 50.0f, "White", 720, -3360, -3360 };
    creditsText[15] = { "Programming", 60.0f, "Yellow", 720, -3460, -3460 };
    creditsText[16] = { "Cheng Ding Xiang", 50.0f, "White", 720, -3520, -3520 };
    creditsText[17] = { "Gerald Wong", 50.0f, "White", 720, -3580, -3580 };
    creditsText[18] = { "Audio", 60.0f, "Yellow", 720, -3680, -3680 };
    creditsText[19] = { "Cheng Ding Xiang", 50.0f, "White", 720, -3740, -3740 };
    creditsText[20] = { "Gerald Wong", 50.0f, "White", 720, -3800, -3800 };
    creditsText[21] = { "Created at", 60.0f, "Yellow", 720, -4060, -4060 };
    creditsText[22] = { "DigiPen Institute of Technology Singapore", 50.0f, "White", 720, -4120, -4120 };
    creditsText[23] = { "PRESIDENT", 60.0f, "Yellow", 720, -4260, -4260 };
    creditsText[24] = { "CLAUDE COMAIR", 50.0f, "White", 720, -4320, -4320 };
    creditsText[25] = { "EXECUTIVES", 60.0f, "Yellow", 720, -4420, -4420 };
    creditsText[26] = { "JASON CHU    SAMIR ABOU SAMRA    MICHELE COMAIR", 35.0f, "White", 720, -4480, -4480 };
    creditsText[27] = { "ANGELA KUGLER    ERIK MOHRMANN", 35.0f, "White", 720, -4540, -4540 };
    creditsText[28] = { "BENJAMIN ELLINGER    MELVIN GONSALVEZ", 35.0f, "White", 720, -4600, -4600 };
    creditsText[29] = { "THANKS FOR PLAYING!", 50.0f, "Yellow", 720, -5500, -5500 };
    creditsText[30] = { "PRESS ESCAPE TO GO BACK", 40.0f, "White", 720, -5600, -5600 };

    creditsImage[0] = { "Assets/DigiPen_Black.jpg", 0, -1500, nullptr, -1500 };
    creditsImage[1] = { "Assets/Logo.png", 0, -600, nullptr, -600 };

    for (auto& image : creditsImage) {
        image.imageToDraw = AEGfxTextureLoad(image.imageToDrawDirectory.c_str());
    }

    AEGfxMeshStart();
    AEGfxTriAdd(
        -0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
        0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
        -0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
    AEGfxTriAdd(
        0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
        0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
        -0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
    imageMesh = AEGfxMeshEnd();
}

void CreditsUpdate() {

    if (AEInputCheckTriggered(AEVK_ESCAPE)) {
        gGameStateNext = GS_MAINMENU;
    }

    // Update the position of each credits item
    for (auto& text : creditsText) {
        text.movingYPosition += 2;
    }

    creditsImage[1].movingYPosition += 2;
    creditsImage[0].movingYPosition += 2;
}

void CreditsDraw() {
    AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);
    float screenHeight = static_cast<float>(AEGfxGetWindowHeight());

    // Draw each credits text
    for (const auto& text : creditsText) {

        // Convert screen coordinates to normalized coordinates
        float normalizedY = ((text.movingYPosition + screenHeight / 2) / screenHeight) * 2.0f - 1.0f;
        normalizedY = 1.0f - normalizedY;

        if (text.textToWrite == "THANKS FOR PLAYING!") {
            if (normalizedY < 0.4f) {
                normalizedY = 0.4f;
            }
        }
        else if (text.textToWrite == "PRESS ESCAPE TO GO BACK") {
            if (normalizedY < 0.5f) {
                normalizedY = 0.5f;
            }
        }

        if (text.fontColor == "Yellow") {
            AEGfxPrint(textFont, text.textToWrite.c_str(), -0.5f, -normalizedY, 1, 252.0f / 255.0f, 255.0f / 255.0f, 0.0f, 1.0f);
        }
        else {
            AEGfxPrint(textFont, text.textToWrite.c_str(), -0.5f, -normalizedY, 1, 1.0f, 1.0f, 1.0f, 1.0f);
        }
    }

    // Draw each credits image
    for (const auto& image : creditsImage) {
        AEMtx33 transform = { 0 }, scaleM = { 0 }, rotate = { 0 }, translate = { 0 };

        AEVec2 scale;

        if (image.imageToDrawDirectory == "Assets/DigiPen_Black.jpg") {
            AEVec2Set(&scale, 1600, 900);
        }
        else {
            AEVec2Set(&scale, 1100, 500);
        }

        scaleM = { 0 };
        AEMtx33Scale(&scaleM, scale.x, scale.y);

        AEMtx33Identity(&rotate);

        AEMtx33Trans(&translate, static_cast<float>(image.xScreenPosition), static_cast<float>(image.movingYPosition));

        AEMtx33Concat(&transform, &rotate, &scaleM);
        AEMtx33Concat(&transform, &translate, &transform);

        AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);

        AEGfxTextureSet(image.imageToDraw, 0, 0);

        AEGfxSetTransform(transform.m);

        AEGfxMeshDraw(imageMesh, AE_GFX_MDM_TRIANGLES);
    }

}

void CreditsExit() {

    for (auto& image : creditsImage) {
        if (image.imageToDraw != nullptr) {
            AEGfxTextureUnload(image.imageToDraw);
            image.imageToDraw = nullptr;
        }
    }

    if (imageMesh != nullptr) {
        AEGfxMeshFree(imageMesh);
    }

    AEGfxDestroyFont(textFont);
}
