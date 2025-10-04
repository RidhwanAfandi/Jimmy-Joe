#include <AEEngine.h>

enum LogoState {
    GAME_LOGO_FADE_IN,
    GAME_LOGO_DISPLAY,
    GAME_LOGO_FADE_OUT,
    SCHOOL_LOGO_FADE_IN,
    SCHOOL_LOGO_DISPLAY,
    SCHOOL_LOGO_FADE_OUT,
    EXIT_TO_MENU
};

namespace {
	float alpha;
    float timer;
	AEGfxTexture* gameLogoTexture;
	AEGfxTexture* schoolLogoTexture;
	AEGfxTexture* currentLogo;
    LogoState state;
}

bool LogoLoad();
void LogoStart();
void LogoUpdate();
void LogoDraw();
void LogoExit();