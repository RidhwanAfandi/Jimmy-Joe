#include "ExpPickup.h"


// constructor
ExpPickup::ExpPickup() :
    GameObject(TYPE_EXPPICKUP),
    minForce(100.0f),
    maxForce(150.0f),
    collected(false),
    bouncePhase(false),
    startingBounceDuration(0.3f),
    bounceDurationCounter(0.0f),
    startingSuckForce(300.0f),
    suckForce(0.0f),
    bounceForce(350.0f),
    timeSinceCollected(0.0f),
    expValue(2.0f)
{
    player = GameObjectManager::GetInstance().GetPlayerGameObject();
    if (gGameStateCurr == GS_GAME2)
    {
		player1 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(0);
        player2 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(1);
	}
    scale = { 20.0f, 20.0f };
    sortingLayer = 2;
}

void ExpPickup::Start()
{
    bounceDurationCounter = startingBounceDuration;
    suckForce = startingSuckForce;
    isActive = true;

    // Assign a random direction
    float angle = static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * 2.0f * PI;
    float force = static_cast<float>(rand()) / RAND_MAX * maxForce + minForce;

    velCurr.x = cos(angle) * force;
    velCurr.y = sin(angle) * force;
}

void ExpPickup::SetPosition(AEVec2 pos)
{
    posCurr = pos;
}

void ExpPickup::Update()
{
    if (!isActive) return;

    posCurr.x += velCurr.x * static_cast<float>(AEFrameRateControllerGetFrameTime());
    posCurr.y += velCurr.y * static_cast<float>(AEFrameRateControllerGetFrameTime());

    float drag = 0.95f;
    velCurr.x *= drag;
    velCurr.y *= drag;

    if (collected)
    {
        if (bouncePhase)
        {
            bounceDurationCounter -= static_cast<float>(AEFrameRateControllerGetFrameTime());

            if (bounceDurationCounter <= 0)
            {
                bouncePhase = false; // End bounce phase
                timeSinceCollected = 0.0f; // Reset or start time tracking
            }
        }
        else
        {
            timeSinceCollected += static_cast<float>(AEFrameRateControllerGetFrameTime());

            float increasingSuckForce = suckForce + (timeSinceCollected * 100.0f);

            AEVec2 directionToPlayer;
            if (gGameStateCurr == GS_GAME2)
            {

                AEVec2 distanceVec, distanceVec2;
                AEVec2Sub(&distanceVec, &player1->posCurr, &this->posCurr);
                AEVec2Sub(&distanceVec2, &player2->posCurr, &this->posCurr);

                if (AEVec2Length(&distanceVec) < AEVec2Length(&distanceVec2))
                {
					AEVec2Sub(&directionToPlayer, &player1->posCurr, &this->posCurr);
					AEVec2Normalize(&directionToPlayer, &directionToPlayer);

					velCurr.x = directionToPlayer.x * increasingSuckForce;
					velCurr.y = directionToPlayer.y * increasingSuckForce;

                    if (AEVec2Length(&distanceVec) <= 25.0f)
                    {
						OnPlayerPickup();
					}
				}
                else
                {
					AEVec2Sub(&directionToPlayer, &player2->posCurr, &this->posCurr);
					AEVec2Normalize(&directionToPlayer, &directionToPlayer);

					velCurr.x = directionToPlayer.x * increasingSuckForce;
					velCurr.y = directionToPlayer.y * increasingSuckForce;

					AEVec2 distanceVec;
					AEVec2Sub(&distanceVec, &player2->posCurr, &this->posCurr);
                    if (AEVec2Length(&distanceVec) <= 25.0f)
                    {
						OnPlayerPickup();
					}
				}
            }
            else
            {
                AEVec2Sub(&directionToPlayer, &player->posCurr, &this->posCurr);
                AEVec2Normalize(&directionToPlayer, &directionToPlayer);

                velCurr.x = directionToPlayer.x * increasingSuckForce;
                velCurr.y = directionToPlayer.y * increasingSuckForce;

                AEVec2 distanceVec;
                AEVec2Sub(&distanceVec, &player->posCurr, &this->posCurr);
                if (AEVec2Length(&distanceVec) <= 25.0f)
                {
                    OnPlayerPickup();
                }
            }

        }
    }
    else
    {
        AEVec2 distanceVec;
        if (gGameStateCurr == GS_GAME2)
        {
            AEVec2Sub(&distanceVec, &player1->posCurr, &this->posCurr);
            if (AEVec2Length(&distanceVec) <= player1->pickupRadius)
            {
                collected = true;
                bouncePhase = true; // Start bounce phase
                bounceDurationCounter = startingBounceDuration; // Reset bounce duration counter

                // Apply initial bounce
                AEVec2Normalize(&distanceVec, &distanceVec);
                velCurr.x -= distanceVec.x * bounceForce;
                velCurr.y -= distanceVec.y * bounceForce;
            }

            AEVec2Sub(&distanceVec, &player2->posCurr, &this->posCurr);
            if (AEVec2Length(&distanceVec) <= player2->pickupRadius)
            {
                collected = true;
                bouncePhase = true; // Start bounce phase
                bounceDurationCounter = startingBounceDuration; // Reset bounce duration counter

                // Apply initial bounce
                AEVec2Normalize(&distanceVec, &distanceVec);
                velCurr.x -= distanceVec.x * bounceForce;
                velCurr.y -= distanceVec.y * bounceForce;
            }
        }
        else
        {
            AEVec2Sub(&distanceVec, &player->posCurr, &this->posCurr);
            if (AEVec2Length(&distanceVec) <= player->pickupRadius)
            {
                collected = true;
                bouncePhase = true; // Start bounce phase
                bounceDurationCounter = startingBounceDuration; // Reset bounce duration counter

                // Apply initial bounce
                AEVec2Normalize(&distanceVec, &distanceVec);
                velCurr.x -= distanceVec.x * bounceForce;
                velCurr.y -= distanceVec.y * bounceForce;
            }
        }
    }
}


void ExpPickup::OnCollision(GameObject* collided)
{
    UNREFERENCED_PARAMETER(collided);
}

void ExpPickup::OnPlayerPickup()
{
    player->OnExpCollected(expValue);
    Destroy();
}

void ExpPickup::Destroy()
{
    GameObject::Destroy();
    isActive = false;
    collected = false;
    bouncePhase = false;
    bounceDurationCounter = startingBounceDuration;
}