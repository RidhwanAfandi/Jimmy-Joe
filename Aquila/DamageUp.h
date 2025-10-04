#pragma once
#include "PowerUp.h"

// Forward declaration
class Player;

class DamageUp : public PowerUp {
public:
    DamageUp();

    void Init() override;
    void Update() override;
    void Destroy() override;
    void IncreaseLevel() override;
};
