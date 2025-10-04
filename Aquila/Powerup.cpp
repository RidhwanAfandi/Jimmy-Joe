#include "PowerUp.h"
#include "GameObjectManager.h"
#include "Player.h"
#include "BulletUp.h"

PowerUp::PowerUp(PowerUpType type) : powerUpType(type), level(1), maxLevel(5)
{

}

void PowerUp::Init() 
{
}

void PowerUp::Update() 
{
}

void PowerUp::Destroy() 
{

}

void PowerUp::IncreaseLevel()
{
	level++;
	if (level >= maxLevel)
	{
		level = maxLevel;
		printf("MAX LEVEL ALREADY\n");
	}
}
