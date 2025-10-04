#include "ExpSpawnerManager.h"
#include "GameObjectManager.h"
#include "ExpPickup.h"

int maxExpOnMap = 500;
const float redExpValue = 10;
const float greenExpValue = 3;
const float blueExpValue = 1;

// constructor
ExpSpawnerManager::ExpSpawnerManager()
{

}

void ExpSpawnerManager::Free()
{
    while (!expPickUps.empty())
    {
        expPickUps.pop();
    }
}

void ExpSpawnerManager::SpawnExp(AEVec2 position, float totalExpValue)
{
    while (totalExpValue > 0)
    {
        ExpPickup* expPickup = nullptr;

        int currentTexture = 0; 
        float expValue = blueExpValue; 

        if (totalExpValue >= redExpValue)
        {
            currentTexture = 2; 
            expValue = redExpValue;
        }
        else if (totalExpValue >= greenExpValue)
        {
            currentTexture = 1; 
            expValue = greenExpValue;
        }

        if (expPickUps.size() >= maxExpOnMap)
        {
            expPickup = expPickUps.front();
            expPickUps.pop();
            expPickup->isActive = false;
            expPickup->collected = false;
        }
        else
        {
            expPickup = static_cast<ExpPickup*>(GameObjectManager::GetInstance().GetOrCreateExpPickup());
        }

        if (expPickup)
        {
            expPickup->Start();
            expPickup->expValue = expValue;
            expPickup->SetPosition(position);
            expPickup->currentTexture = currentTexture;
            expPickup->isActive = true;
            expPickup->collected = false;

            expPickUps.push(expPickup);
        }

        totalExpValue -= expValue;
    }
}