#pragma once
#include "PowerUp.h"


class GarlicUp : public PowerUp {
public:
    GarlicUp();

    // Override the PowerUp's virtual methods
    void Init() override;
    void Update() override;
    void Destroy() override;
    void IncreaseLevel() override;
};
