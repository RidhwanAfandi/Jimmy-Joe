#include "Garlic.h"
#include "GameObjectManager.h"
#include "Player.h"
#include "RangeEnemy.h"
#include "Enemy.h"


Player* playerGameObject;
bool garlicUsed = false;

// Obstacles constructor
Garlic::Garlic() : GameObject(TYPE_GARLIC)
{
	scale = { 300.f,300.f };

}

void Garlic::Start()
{
	sortingLayer = 1;
}

void Garlic::Update()
{
	if (!playerGameObject)
	{
		playerGameObject = dynamic_cast<Player*>(GameObjectManager::GetInstance().GetPlayerGameObject());
	}

	posCurr.x = playerGameObject->posCurr.x;
	posCurr.y = playerGameObject->posCurr.y;

	garlicCountdownCounter += static_cast<float>(AEFrameRateControllerGetFrameTime());

}

void Garlic::OnCollision(GameObject* collided)
{
	if (playerGameObject->isDead) return;

	if (garlicCountdownCounter >= garlicCountdownDuration)
	{
		if (collided->type == TYPE_RANGE_ENEMY)
		{
			RangeEnemy* rangeEnemy = dynamic_cast<RangeEnemy*>(collided);
			rangeEnemy->TakeDamage(playerGameObject->attackPower);
			garlicUsed = true;
		}
		else if (collided->type == TYPE_ENEMY)
		{
			Enemy* enemy = dynamic_cast<Enemy*>(collided);
			enemy->TakeDamage(playerGameObject->attackPower);
			garlicUsed = true;
		}
	}


}

void Garlic::PostCollision(GameObject* collided)
{
	UNREFERENCED_PARAMETER(collided);
	if (garlicUsed)
	{
		garlicCountdownCounter = 0.0f;
		garlicUsed = false;
	}
}

void Garlic::Destroy()
{

}