#include <algorithm>
#include <set>
#include <random> 
#include <chrono>
#include "PowerUpManager.h"
#include "BulletUp.h"
#include "FireRateUp.h"
#include "DamageUp.h"
#include "GarlicUp.h"
#include "BookUp.h"
#include "GameStateManager.h"

void PowerUpManager::Init()
{
    AddPowerUp(POWERUP_BULLETUP);
    AddPowerUp(POWERUP_FIRERATEUP);
    AddPowerUp(POWERUP_DAMAGEUP);
    if (gGameStateCurr != GS_GAME2)
    AddPowerUp(POWERUP_GARLIC);
    //AddPowerUp(POWERUP_BOOK);
}

void PowerUpManager::Update()
{
    for (auto& powerup : powerUps)
    {
        if (powerup)
        {
            powerup->Update();
        }
    }
}

void PowerUpManager::Exit()
{
    powerUps.clear();
}

void PowerUpManager::AddPowerUp(PowerUpType powerUpType) 
{
    bool found = false;

    for (auto& powerUp : powerUps)
    {
        if (powerUp->GetType() == powerUpType)
        {
            powerUp->IncreaseLevel();
            found = true;
            break;
        }
    }

    if (!found)
    {
        std::unique_ptr<PowerUp> powerUp;
        switch (powerUpType)
        {
        case POWERUP_BULLETUP:
            powerUp = std::make_unique<BulletUp>();
            break;
        case POWERUP_FIRERATEUP:
            powerUp = std::make_unique<FireRateUp>();
            break;
        case POWERUP_DAMAGEUP:
            powerUp = std::make_unique<DamageUp>();
            break;
        case POWERUP_GARLIC:
            powerUp = std::make_unique<GarlicUp>();
            break;
        }

        powerUps.push_back(std::move(powerUp));
    }

}

std::vector<PowerUp*> PowerUpManager::GetNonMaxLevelPowerUps()
{
    std::vector<PowerUp*> nonMaxLevelPowerUps;

    for (auto& powerUp : powerUps)
    {
        if (!powerUp->IsMaxLevel())
        {
            nonMaxLevelPowerUps.push_back(powerUp.get());
        }
    }
    return nonMaxLevelPowerUps;
}

std::vector<PowerUp*> PowerUpManager::GetUniqueNonMaxLevelPowerUps(size_t count)
{
    std::vector<PowerUp*> result;
    std::vector<PowerUp*> nonMaxLevelPowerUps = GetNonMaxLevelPowerUps();

    if (nonMaxLevelPowerUps.empty()) 
    {
        printf("Result Count: 0\n");
        return result;
    }

    auto now = std::chrono::system_clock::now().time_since_epoch().count();
    unsigned seed = static_cast<unsigned>(now % UINT_MAX);
    std::default_random_engine engine(seed);

    std::shuffle(nonMaxLevelPowerUps.begin(), nonMaxLevelPowerUps.end(), engine);

    std::set<PowerUpType> seenTypes;

    for (PowerUp* pu : nonMaxLevelPowerUps)
    {
        if (seenTypes.insert(pu->GetType()).second)
        {
            result.push_back(pu);
            if (result.size() == count)
            {
                return result;
            }
        }
    }

    if (result.size() < count) {
        // Shuffle again for random duplicates
        std::shuffle(nonMaxLevelPowerUps.begin(), nonMaxLevelPowerUps.end(), engine);
        while (result.size() < count) {
            for (PowerUp* pu : nonMaxLevelPowerUps) {
                if (result.size() >= count) break; 
                result.push_back(pu);
            }
            if (nonMaxLevelPowerUps.empty()) break;
        }
    }


    return result;
}


