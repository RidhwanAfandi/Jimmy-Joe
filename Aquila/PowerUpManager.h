#pragma once

#include <memory>
#include <vector>
#include "PowerUp.h"
#include "Player.h"

class PowerUpManager 
{
public:
    static PowerUpManager& GetInstance() 
    {
        static PowerUpManager instance;
        return instance;
    }
    void Init();
    void Update();
    void Exit();
    void AddPowerUp(PowerUpType powerUpType);
    const std::vector<std::unique_ptr<PowerUp>>& GetPowerUps() const { return powerUps; }
    std::vector<PowerUp*> GetNonMaxLevelPowerUps();
    std::vector<PowerUp*> GetUniqueNonMaxLevelPowerUps(size_t count);

private:
    std::vector<std::unique_ptr<PowerUp>> powerUps;

};
