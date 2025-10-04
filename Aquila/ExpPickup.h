#pragma once

#include "GameObject.h"
#include "Player.h"
#include "GameObjectManager.h"
#include "GameStateManager.h"

class ExpPickup : public GameObject
{
public:
    Player* player;
    Player* player1;
    Player* player2;
    float minForce;
    float maxForce;
    bool collected;
    bool bouncePhase; 
    float startingSuckForce;
    float suckForce;
    float bounceForce;
    float startingBounceDuration;
    float bounceDurationCounter;
    float timeSinceCollected;
    float expValue; // placeholder

    ExpPickup();
    void SetPosition(AEVec2 pos);
    void Start() override;
    void Update() override;
    void OnCollision(GameObject* collided) override;
    void Destroy() override;
    void OnPlayerPickup();
};
