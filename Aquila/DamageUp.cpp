#include "DamageUp.h"
#include "GameObjectManager.h"
#include "Player.h"
#include "GameStateManager.h"

// Constructor
DamageUp::DamageUp() : PowerUp(POWERUP_DAMAGEUP)
{
    name = "Damage Up";
    description = "Increase Damage";
    level = 1;
    maxLevel = 5;
}

void DamageUp::Init()
{

}

void DamageUp::Update()
{

}


void DamageUp::Destroy()
{

}

void DamageUp::IncreaseLevel()
{
    PowerUp::IncreaseLevel();

    if (gGameStateCurr == GS_GAME2)
    {
        Player* player1 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(0);
        Player* player2 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(1);
        player1->attackPower += 5.0f;
	    player2->attackPower += 5.0f;
    }
    else
    {
        Player* player = GameObjectManager::GetInstance().GetPlayerGameObject();
        player->attackPower += 5.0f;
    }
}
