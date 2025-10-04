#pragma once
#include "PowerUp.h"

// Forward declaration
class Player;

class FireRateUp : public PowerUp {
public:
    FireRateUp();

    void Init() override;
    void Update() override;
    void Destroy() override;
    void IncreaseLevel() override;
};
