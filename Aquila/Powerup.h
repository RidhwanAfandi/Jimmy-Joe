#pragma once
#include <string>

enum PowerUpType
{
    POWERUP_NONE,
    POWERUP_BULLETUP,
    POWERUP_MAXHEALTHUP,
    POWERUP_MOVEMENTSPEEDUP,
    POWERUP_FIRERATEUP,
    POWERUP_DAMAGEUP,
    POWERUP_GARLIC,
    POWERUP_BOOK,
    POWERUP_PIERCEUP
};

class PowerUp
{
public:
    int level;
    int maxLevel;
    std::string name;
    std::string description;
    PowerUpType powerUpType;


    PowerUp(PowerUpType type);
    virtual ~PowerUp() = default;
    virtual void Init();
    virtual void Update();
    virtual void Destroy();
    virtual void IncreaseLevel() = 0;

    PowerUpType GetType() const { return powerUpType; }
    int GetLevel() const { return level; }
    bool IsMaxLevel() const { return level >= maxLevel; }
};
