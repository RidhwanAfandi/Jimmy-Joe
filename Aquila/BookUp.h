#pragma once
#include "PowerUp.h"


class BookUp : public PowerUp {
public:
    BookUp();

    // Override the PowerUp's virtual methods
    void Init() override;
    void Update() override;
    void Destroy() override;
    void IncreaseLevel() override;
};
