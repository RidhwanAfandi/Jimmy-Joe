#pragma once

// Include necessary headers
#include "AEEngine.h"
#include "UIButton.h"
#include "Powerup.h"

class UIManager
{
public:
    static UIManager& GetInstance()
    {
        static UIManager instance; // Guaranteed to be destroyed. Instantiated on first use.
        return instance;
    }

    bool powerUpSelectionOpen = false;
    void Init();
    void Update();
    void Exit();
    s8 GetFont() const;

    // print functions
    void PrintLoadingText();
    void PrintPlayerLevel(int level);
    void InitSkillButtons();
    void DrawSkillButtons();
    void CallLevelUp(PowerUp* powerUp);
    void OpenPowerUpSelection();

    void CenterTextX(const std::string& text, float areaWidth, float fixedY, float scale, float xOffset = 0.0f);
    void SearchDrawText(Button& button, const PowerUp& powerUp, int slot);
    void DrawBulletUpText(Button& button, const PowerUp& powerUp, int slot);
    void DrawFireRateUpText(Button& button, const PowerUp& powerUp, int slot);
    void DrawDamageUpText(Button& button, const PowerUp& powerUp, int slot);
    void DrawGarlicUpText(Button& button, const PowerUp& powerUp, int slot);
    void DrawBookUpText(Button& button, const PowerUp& powerUp, int slot);


private:
    UIManager();
    ~UIManager();
    UIManager(const UIManager&) = delete;
    UIManager& operator=(const UIManager&) = delete;

    s8 font;
    Button skill1;
    Button skill2;
    Button skill3;
};

