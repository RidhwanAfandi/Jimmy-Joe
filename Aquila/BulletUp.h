#pragma once
#include "PowerUp.h"

// Forward declaration
class Player;

class BulletUp : public PowerUp {
public:
    BulletUp();

    // Override the PowerUp's virtual methods
    void Init() override;
    void Update() override;
    void Destroy() override;
    void IncreaseLevel() override;
};
