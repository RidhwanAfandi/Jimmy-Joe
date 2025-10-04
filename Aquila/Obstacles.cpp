#include "Obstacles.h"
#include "ExpPickup.h"
#include "ExpSpawnerManager.h"


// Obstacles constructor
Obstacles::Obstacles() : GameObject(TYPE_OBSTACLES),
    expToSpawn(10),
    timeToDestroy(10.0f),
    currentCounter(0.0f),
    destructionStarted(false)
{

}

void Obstacles::Update()
{
    if (destructionStarted)
    {
        currentCounter += static_cast<float>(AEFrameRateControllerGetFrameTime()); // Decrement the countdown by delta time

        if (currentCounter >= timeToDestroy)
        {
            FinishDestruction();
        }
    }
}

void Obstacles::FinishDestruction()
{
    isActive = false;
    destructionStarted = false;
    currentCounter = 0.0f;
}

void Obstacles::Destroy()
{
    GameObject::Destroy();
    destructionStarted = true;
    checkCollision = false;

    // Spawn exp pickups
    ExpSpawnerManager::GetInstance().SpawnExp(posCurr, 6.0f);

    currentTexture = 1;

}

