#include "BulletUp.h"
#include "GameObjectManager.h"
#include "Player.h"
#include "GamestateManager.h"

// Constructor
BulletUp::BulletUp() : PowerUp(POWERUP_BULLETUP)
{
    name = "Bullet Upgrade";
    description = "Add Bullet";
    level = 1;
    maxLevel = 4;
}

void BulletUp::Init()
{

}

void BulletUp::Update()
{

}


void BulletUp::Destroy()
{

}

void BulletUp::IncreaseLevel()
{
    PowerUp::IncreaseLevel();

    if (gGameStateCurr == GS_GAME2)
    {
        Player* player1 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(0);
        Player* player2 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(1);
		player1->bulletLevel++;
        player2->bulletLevel++;
	}
    else
    {
        Player* player = GameObjectManager::GetInstance().GetPlayerGameObject();
        player->bulletLevel++;
    }
}
