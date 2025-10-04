/******************************************************************************/
/*!
\file		GameState_Logo.cpp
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
#include "GameState_Logo.h"
#include "GameStateManager.h"

namespace {

    enum LogoState {
        SCHOOL_LOGO_FADE_IN,
        SCHOOL_LOGO_DISPLAY,
        SCHOOL_LOGO_FADE_OUT,
        GAME_LOGO_FADE_IN,
        GAME_LOGO_DISPLAY,
        GAME_LOGO_FADE_OUT,
        EXIT_TO_MENU
    };

    struct Logo {
        AEGfxTexture* gameLogoTexture;
        AEGfxTexture* schoolLogoTexture;
        float overlayAlpha;
        float timer;
        LogoState state;
    };

    Logo logo;

    // Duration for fade-in and fade-out effects
    const float FADE_DURATION = 1.5f;

    // How long to display the logo at full opacity
    const float DISPLAY_DURATION = 1.5f;

    AEGfxVertexList* pMesh;
}

bool LogoLoad() {
    return true;
}

void LogoStart() {
    AEGfxMeshStart();
    AEGfxTriAdd(
        -0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
        0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
        -0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
    AEGfxTriAdd(
        0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
        0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
        -0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
    pMesh = AEGfxMeshEnd();

    logo.schoolLogoTexture = AEGfxTextureLoad("Assets/DigiPen_BLACK.jpg");
    logo.gameLogoTexture = AEGfxTextureLoad("Assets/Logo.png");

    logo.overlayAlpha = 1.0f;
    logo.timer = 0.0f;

    logo.state = SCHOOL_LOGO_FADE_IN;
}

void LogoUpdate() {

    // Skip logo if L/R mouse button, escape, enter or space is pressed.
    if (AEInputCheckTriggered(AEVK_LBUTTON) || AEInputCheckTriggered(AEVK_RBUTTON) || AEInputCheckTriggered(AEVK_ESCAPE) || AEInputCheckTriggered(AEVK_SPACE) || AEInputCheckTriggered(AEVK_RETURN)) {
        gGameStateNext = GS_MAINMENU;
        return;
    }

    logo.timer += static_cast<float>(AEFrameRateControllerGetFrameTime());

    switch (logo.state) {
    case SCHOOL_LOGO_FADE_IN:
        if (logo.timer > FADE_DURATION) {
            logo.state = SCHOOL_LOGO_DISPLAY;
            logo.timer = 0.0f;
        }
        else {
            logo.overlayAlpha = 1.0f - (logo.timer / FADE_DURATION);
        }
        break;
    case SCHOOL_LOGO_DISPLAY:
        if (logo.timer > DISPLAY_DURATION) {
            logo.state = SCHOOL_LOGO_FADE_OUT;
            logo.timer = 0.0f;
        }
        break;
    case SCHOOL_LOGO_FADE_OUT:
        if (logo.timer > FADE_DURATION) {
            logo.state = GAME_LOGO_FADE_IN;
            logo.timer = 0.0f;
        }
        else {
            logo.overlayAlpha = logo.timer / FADE_DURATION;
        }
        break;
    case GAME_LOGO_FADE_IN:
        if (logo.timer > FADE_DURATION) {
            logo.state = GAME_LOGO_DISPLAY;
            logo.timer = 0.0f;
        }
        else {
            logo.overlayAlpha = 1.0f - (logo.timer / FADE_DURATION);
        }
        break;
    case GAME_LOGO_DISPLAY:
        if (logo.timer > DISPLAY_DURATION) {
            logo.state = GAME_LOGO_FADE_OUT;
            logo.timer = 0.0f;
        }
        break;
    case GAME_LOGO_FADE_OUT:
        if (logo.timer > FADE_DURATION) {
            logo.state = EXIT_TO_MENU;
        }
        else {
            logo.overlayAlpha = logo.timer / FADE_DURATION;
        }
        break;
    case EXIT_TO_MENU:
        gGameStateNext = GS_MAINMENU;
        break;
    }
}

void LogoDraw() {

    AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);

    AEMtx33 transform;
    AEMtx33 scaleM, rotate, translate;

    AEGfxTexture* currentTexture;

    if (logo.state <= SCHOOL_LOGO_FADE_OUT) {
        currentTexture = logo.schoolLogoTexture;
        AEMtx33Scale(&scaleM, 1600, 900);
    }
    else {
        currentTexture = logo.gameLogoTexture;
        AEMtx33Scale(&scaleM, 1100, 500);
    }

    AEMtx33Identity(&rotate);
    AEMtx33Trans(&translate, 0, 0);
    AEMtx33Concat(&transform, &rotate, &scaleM);
    AEMtx33Concat(&transform, &translate, &transform);

    AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
    AEGfxSetBlendMode(AE_GFX_BM_BLEND);
    AEGfxSetTransparency(1.0f);
    AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);

    // Draw Logos
    AEGfxTextureSet(currentTexture, 0, 0);
    AEGfxSetTransform(transform.m);
    AEGfxMeshDraw(pMesh, AE_GFX_MDM_TRIANGLES);

    // Draw fading
    AEGfxSetRenderMode(AE_GFX_RM_COLOR);
    AEGfxSetColorToMultiply(0.0f, 0.0f, 0.0f, logo.overlayAlpha);
    AEGfxSetBlendMode(AE_GFX_BM_BLEND);
    AEGfxSetTransparency(1.0f);
    AEGfxSetTransform(transform.m);
    AEGfxMeshDraw(pMesh, AE_GFX_MDM_TRIANGLES);
}

void LogoExit() {
    AEGfxMeshFree(pMesh);
    AEGfxTextureUnload(logo.gameLogoTexture);
    AEGfxTextureUnload(logo.schoolLogoTexture);
}
