#include "FireRateUp.h"
#include "GameObjectManager.h"
#include "GameStateManager.h"
#include "Player.h"
#include "GameStateManager.h"

// Constructor
FireRateUp::FireRateUp() : PowerUp(POWERUP_FIRERATEUP)
{
    name = "Fire Rate Up";
    description = "Increase Fire Rate";
    level = 1;
    maxLevel = 5;
}

void FireRateUp::Init()
{

}

void FireRateUp::Update()
{

}


void FireRateUp::Destroy()
{

}

void FireRateUp::IncreaseLevel()
{
    PowerUp::IncreaseLevel();
    if (gGameStateCurr == GS_GAME2)
    {
        Player* player1 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(0);
        Player* player2 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(1);
	    player1->fireRate -= 0.07f;
        player2->fireRate -= 0.07f;
    }
    else
    {
        Player* player = GameObjectManager::GetInstance().GetPlayerGameObject();
        player->fireRate -= 0.07f;
    }
}
