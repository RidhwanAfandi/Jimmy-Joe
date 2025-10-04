#include <string>
#include <vector>
#include <iostream>
#include "PowerUpManager.h"
#include "UIManager.h"
#include "GameStateManager.h"
#include "BulletUp.h"
#include "FireRateUp.h"
#include "DamageUp.h"
#include "GarlicUp.h"
#include "BookUp.h"

bool init = false;

AEGfxTexture* skillButtonTexture = nullptr;
std::vector<PowerUp*> powerUpsToDisplay;
Player* uiPlayer;

float countdownTimer = 0.0f;
float countdownDuration = 0.1f;


UIManager::UIManager() : font(0)
{
}


void UIManager::Init()
{
    font = AEGfxCreateFont("Assets/liberation-mono.ttf", 72);
    InitSkillButtons();
    init = true;
    uiPlayer = GameObjectManager::GetInstance().GetPlayerGameObject();

}

void UIManager::Update()
{
    if (!init)
    {
        Init();
    }

    if(!uiPlayer) uiPlayer = GameObjectManager::GetInstance().GetPlayerGameObject();


    if (uiPlayer->skillPoints > 0 && countdownTimer <= 0.0f)
    {
        countdownTimer = countdownDuration;
    }

    if (countdownTimer > 0.0f && !powerUpSelectionOpen)
    {
        countdownTimer -= static_cast<float>(AEFrameRateControllerGetFrameTime());

        if (countdownTimer <= 0.0f)
        {
            OpenPowerUpSelection();
        }
    }
}

void UIManager::Exit()
{
    if (font)
    {
        AEGfxDestroyFont(font);
        font = 0;
    }

    if (skillButtonTexture)
    {
        AEGfxTextureUnload(skillButtonTexture);
        skillButtonTexture = nullptr;
    }

    // Free the buttons
    FreeButton(&skill1);
    FreeButton(&skill2);
    FreeButton(&skill3);

    powerUpsToDisplay.clear();

    powerUpSelectionOpen = false;
    init = false; 

}


UIManager::~UIManager()
{
    Exit();
}

s8 UIManager::GetFont() const
{
    return font;
}

void UIManager::PrintLoadingText()
{
    if (!init) 
    {
        Init();
    }
    AEGfxPrint(font,           // font handle given by AEGfxCreateFont()
        "Loading....",   // null-terminated c-string to print
        -0.2f,             // x position on normalized coordinates, ranging from -1.f to 1.f
        0.1f,             // y position in normalized coordinates, ranging from -1.f to 1.f
        0.8f,             // how much to scale the text by
        1.f,             // percentage of red, ranging from 0.f to 1.f
        1.f,             // percentage of green, ranging from 0.f to 1.f
        1.f,             // percentage of blue, ranging from 0.f to 1.f
        1.f);            // percentage of alpha, ranging from 0.f to 1.f
}

void UIManager::PrintPlayerLevel(int level)
{
    if (!init)
    {
        Init();
    }

    std::string levelText = "";
    float xPosition = 0.92f;
    float yPosition = 0.958f;
    if (uiPlayer->IsMaxLevel(uiPlayer->level))
    {
        xPosition = 0.89f;
        levelText = "LV. MAX";
    }
    else
    {
       levelText = "LV " + std::to_string(level);
    }


    float scale = 0.25f; 

    AEGfxPrint(font, levelText.c_str(), xPosition, yPosition, scale, 1.f, 1.f, 1.f, 1.f);
}

// placeholder
void PlaceHolderButtonCallback()
{

}

void UIManager::InitSkillButtons()
{
    float cardWidth = 400.0f; 
    float cardHeight = 600.0f;
    float gap = 50.0f;

    float totalWidth = (3 * cardWidth) + (2 * gap);

    float firstCardX = -totalWidth / 2 + cardWidth / 2;

    float cardY = 0.0f; 

    skillButtonTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/panelInset_beige.png");

    skill1 = InitButton(firstCardX, cardY, cardWidth, cardHeight, skillButtonTexture, PlaceHolderButtonCallback);
    skill2 = InitButton(firstCardX + cardWidth + gap, cardY, cardWidth, cardHeight, skillButtonTexture, PlaceHolderButtonCallback);
    skill3 = InitButton(firstCardX + 2 * (cardWidth + gap), cardY, cardWidth, cardHeight, skillButtonTexture, PlaceHolderButtonCallback);
}

void UIManager::CallLevelUp(PowerUp* powerUp)
{
    switch (powerUp->GetType())
    {
        case POWERUP_BULLETUP:
        {
            BulletUp* bulletUp = dynamic_cast<BulletUp*>(powerUp);
            if (bulletUp)
            {
                bulletUp->IncreaseLevel();
            }
        }
            break;
        case POWERUP_FIRERATEUP:
        {
            FireRateUp* fireRateUp = dynamic_cast<FireRateUp*>(powerUp);
            if (fireRateUp)
            {
                fireRateUp->IncreaseLevel();
            }
        }
            break;

        case POWERUP_DAMAGEUP:
        {
            DamageUp* damageUp = dynamic_cast<DamageUp*>(powerUp);
            if (damageUp)
            {
                damageUp->IncreaseLevel();
            }
        }

        case POWERUP_GARLIC:
        {
            GarlicUp* garlicUp = dynamic_cast<GarlicUp*>(powerUp);
            if (garlicUp)
            {
                garlicUp->IncreaseLevel();
            }
        }

        break;
    }


    powerUpSelectionOpen = false;
    uiPlayer->skillPoints--;
}


void UIManager::OpenPowerUpSelection()
{
    powerUpsToDisplay = PowerUpManager::GetInstance().GetUniqueNonMaxLevelPowerUps(3);

    if (!powerUpsToDisplay.empty() && powerUpsToDisplay[0] != nullptr)
    {
        skill1.onButtonClick = [this] { this->CallLevelUp(powerUpsToDisplay[0]); };
    }

    if (powerUpsToDisplay.size() > 1 && powerUpsToDisplay[1] != nullptr)
    {
        skill2.onButtonClick = [this] { this->CallLevelUp(powerUpsToDisplay[1]); };
    }

    if (powerUpsToDisplay.size() > 2 && powerUpsToDisplay[2] != nullptr)
    {
        skill3.onButtonClick = [this] { this->CallLevelUp(powerUpsToDisplay[2]); };
    }

    if (powerUpsToDisplay.empty())
    {
        printf("No power-ups available to upgrade.\n");
    }
    else
    {
        powerUpSelectionOpen = true;
    }
}


void UIManager::DrawSkillButtons()
{
    if (powerUpsToDisplay.size() == 0 || !powerUpSelectionOpen) return;

    if (!init)
    {
        Init();
    }

    UpdateButton(&skill1);
    UpdateButton(&skill2);
    UpdateButton(&skill3);

    if (!powerUpSelectionOpen) return;

    DrawButton(&skill1);
    DrawButton(&skill2);
    DrawButton(&skill3);

    // Draw the power-up text for each button if available
    if (powerUpsToDisplay.size() > 0)
    {
        SearchDrawText(skill1, *powerUpsToDisplay[0], 0);
    }

    if (powerUpsToDisplay.size() > 1)
    {
        SearchDrawText(skill2, *powerUpsToDisplay[1], 1);
    }

    if (powerUpsToDisplay.size() > 2)
    {
        SearchDrawText(skill3, *powerUpsToDisplay[2], 2);
    }

}

float NormalizeX(float x)
{
    return (x / (static_cast<float>(AEGfxGetWindowWidth()) * 0.5f)) - 1.0f;
}

float NormalizeY(float y)
{
    return -((y / (static_cast<float>(AEGfxGetWindowHeight()) * 0.5f)) - 1.0f);
}

void UIManager::SearchDrawText(Button& button, const PowerUp& powerUp, int slot)
{
    switch (powerUp.GetType())
    {
    case POWERUP_BULLETUP:
        DrawBulletUpText(button, powerUp, slot);
        break;
    case POWERUP_FIRERATEUP:
        DrawFireRateUpText(button, powerUp, slot);
        break;
    case POWERUP_DAMAGEUP:
        DrawDamageUpText(button, powerUp, slot);
        break;
    case POWERUP_GARLIC:
        DrawGarlicUpText(button, powerUp, slot);
        break;
    case POWERUP_BOOK:
        //DrawDamageUpText(button, powerUp, slot);
        break;
    }
}

void UIManager::CenterTextX(const std::string& text, float areaWidth, float fixedY, float scale, float xOffset)
{
    float textWidth = 0.0f;
    float textHeight = 0.0f;

    // Get the width of the text at the current scale
    AEGfxGetPrintSize(font, text.c_str(), scale, &textWidth, &textHeight);

    // The width returned by AEGfxGetPrintSize is already scaled, so no need to scale it again
    float centeredX = (areaWidth - textWidth) / 2.0f;

    // Now print the text centered on the X axis at the specified Y position
    AEGfxPrint(font, text.c_str(), NormalizeX(centeredX + xOffset), fixedY,
        scale, 1.0f, 1.0f, 1.0f, 1.0f);
}

void UIManager::DrawBulletUpText(Button& button, const PowerUp& powerUp, int slot)
{
    std::string levelText = "";
    if (powerUp.GetLevel() + 1 == powerUp.maxLevel)
    {
        levelText = "Lv." + std::to_string(powerUp.GetLevel()) + " > " + "MAX";
    }
    else
    {
        levelText = "Lv." + std::to_string(powerUp.GetLevel()) + " > " + "Lv." + std::to_string(powerUp.GetLevel() + 1);
    }

    std::string nameText = powerUp.name;
    std::string descriptionText = powerUp.description;


    float nameNormalizedY = NormalizeY(370.0f);
    float levelNormalizedY = NormalizeY(420.0f);
    float descriptionNormalizedY = NormalizeY(470.0f);

    CenterTextX(nameText, button.buttonWidth, nameNormalizedY, 0.5f, 450.0f * slot);
    CenterTextX(levelText, button.buttonWidth, levelNormalizedY, 0.35f, 60.0f + 450.0f * slot);
    CenterTextX(descriptionText, button.buttonWidth, descriptionNormalizedY, 0.35f, 70.0f + 450.0f * slot);
}

void UIManager::DrawFireRateUpText(Button& button, const PowerUp& powerUp, int slot)
{
    std::string levelText = "";
    if (powerUp.GetLevel() + 1 == powerUp.maxLevel)
    {
        levelText = "Lv." + std::to_string(powerUp.GetLevel()) + " > " + "MAX";
    }
    else
    {
        levelText = "Lv." + std::to_string(powerUp.GetLevel()) + " > " + "Lv." + std::to_string(powerUp.GetLevel() + 1);
    }

    std::string nameText = powerUp.name;
    std::string descriptionText = powerUp.description;


    float nameNormalizedY = NormalizeY(370.0f);
    float levelNormalizedY = NormalizeY(420.0f);
    float descriptionNormalizedY = NormalizeY(470.0f);

    CenterTextX(nameText, button.buttonWidth, nameNormalizedY, 0.5f, 450.0f * slot + 20.0f);
    CenterTextX(levelText, button.buttonWidth, levelNormalizedY, 0.35f, 60.0f + 450.0f * slot);
    CenterTextX(descriptionText, button.buttonWidth, descriptionNormalizedY, 0.35f, 450.0f * slot + 20.0f);
}

void UIManager::DrawDamageUpText(Button& button, const PowerUp& powerUp, int slot)
{
    std::string levelText = "";
    if (powerUp.GetLevel() + 1 == powerUp.maxLevel)
    {
        levelText = "Lv." + std::to_string(powerUp.GetLevel()) + " > " + "MAX";
    }
    else
    {
        levelText = "Lv." + std::to_string(powerUp.GetLevel()) + " > " + "Lv." + std::to_string(powerUp.GetLevel() + 1);
    }

    std::string nameText = powerUp.name;
    std::string descriptionText = powerUp.description;


    float nameNormalizedY = NormalizeY(370.0f);
    float levelNormalizedY = NormalizeY(420.0f);
    float descriptionNormalizedY = NormalizeY(470.0f);

    CenterTextX(nameText, button.buttonWidth, nameNormalizedY, 0.5f, 450.0f * slot + 45.0f);
    CenterTextX(levelText, button.buttonWidth, levelNormalizedY, 0.35f, 60.0f + 450.0f * slot);
    CenterTextX(descriptionText, button.buttonWidth, descriptionNormalizedY, 0.35f, 450.0f * slot + 30.0f);
}

void UIManager::DrawGarlicUpText(Button& button, const PowerUp& powerUp, int slot)
{
    std::string levelText = "";
    if (powerUp.GetLevel() + 1 == powerUp.maxLevel)
    {
        levelText = "Lv." + std::to_string(powerUp.GetLevel()) + " > " + "MAX";
    }
    else
    {
        levelText = "Lv." + std::to_string(powerUp.GetLevel()) + " > " + "Lv." + std::to_string(powerUp.GetLevel() + 1);
    }

    std::string nameText = powerUp.name;
    std::string descriptionText = powerUp.description;


    float nameNormalizedY = NormalizeY(370.0f);
    float levelNormalizedY = NormalizeY(420.0f);
    float descriptionNormalizedY = NormalizeY(470.0f);
    float descriptionNormalizedY2 = NormalizeY(500.0f);

    CenterTextX(nameText, button.buttonWidth, nameNormalizedY, 0.5f, 450.0f * slot + 80.0f);
    CenterTextX(levelText, button.buttonWidth, levelNormalizedY, 0.35f, 60.0f + 450.0f * slot);
    CenterTextX("Creates an aura", button.buttonWidth, descriptionNormalizedY, 0.35f, 35.0f + 450.0f * slot);
    CenterTextX("around you", button.buttonWidth, descriptionNormalizedY2, 0.35f, 75.0f + 450.0f * slot);
}


